#include "Leach.h"

Define_Module(Leach);

Leach::Leach()
{
    roundTimer = nullptr;
    advertisementTimer = nullptr;
    scheduleTimer = nullptr;
}

Leach::~Leach()
{
    cancelAndDelete(roundTimer);
    cancelAndDelete(advertisementTimer);
    cancelAndDelete(scheduleTimer);
}

void Leach::initialize()
{
    nodeId = getParentModule()->getIndex();
    isClusterHead = false;
    myClusterHead = -1;
    currentRound = 0;
    state = IDLE;

    clusterHeadProbability = par("clusterHeadProbability").doubleValue();
    roundDuration = par("roundDuration");

    roundTimer = new cMessage("roundTimer");
    advertisementTimer = new cMessage("advertisementTimer");
    scheduleTimer = new cMessage("scheduleTimer");

    // First round with small randomness
    scheduleAt(simTime() + uniform(0, 1), roundTimer);

    EV << "LEACH initialized for node " << nodeId << "\n";
}

void Leach::handleMessage(cMessage *msg)
{
    // SELF MESSAGES
    if (msg->isSelfMessage())
    {
        if (msg == roundTimer)
        {
            startNewRound();
            scheduleAt(simTime() + roundDuration, roundTimer);
        }
        else if (msg == advertisementTimer)
        {
            sendAdvertisement();
        }
        else if (msg == scheduleTimer)
        {
            sendSchedule();
        }
        return;
    }

    // LOWER LAYER PACKETS
    NetworkPacket *pkt = check_and_cast<NetworkPacket*>(msg);

    EnergyModule *energy = check_and_cast<EnergyModule*>(getParentModule()->getSubmodule("energy"));
    energy->setState(EnergyModule::RX);

    std::string type = pkt->getPacketType();

    if (type == "ADV")
    {
        if (!isClusterHead)
        {
            int chId = pkt->getSourceAddr();
            double dist = calculateDistance(nodeId, chId);

            if (myClusterHead == -1 || dist < calculateDistance(nodeId, myClusterHead))
            {
                myClusterHead = chId;
                sendJoinRequest(chId);
            }
        }
        delete pkt;
    }
    else if (type == "JOIN")
    {
        if (isClusterHead)
        {
            clusterMembers.insert(pkt->getSourceAddr());
            EV << "CH " << nodeId << " added member " << pkt->getSourceAddr() << "\n";
        }
        delete pkt;
    }
    else if (type == "DATA")
    {
        if (isClusterHead)
        {
            pkt->setDestAddr(-1);
            pkt->setIsClusterHead(true);
            pkt->setHopCount(pkt->getHopCount() + 1);

            sendToLowerLayer(pkt);
        }
        else delete pkt;
    }
    else delete pkt;
}

void Leach::startNewRound()
{
    currentRound++;
    myClusterHead = -1;
    clusterMembers.clear();

    EV << "Node " << nodeId << " starting round " << currentRound << "\n";

    electClusterHead();

    if (isClusterHead)
    {
        // Small offsets to avoid collisions
        scheduleAt(simTime() + 0.2, advertisementTimer);
        scheduleAt(simTime() + 1.5, scheduleTimer);
    }
}

void Leach::electClusterHead()
{
    EnergyModule *energy = check_and_cast<EnergyModule*>(getParentModule()->getSubmodule("energy"));

    if (energy->isDepleted())
    {
        isClusterHead = false;
        return;
    }

    double threshold = clusterHeadProbability;

    // Simple probability-based election
    double randomValue = uniform(0, 1);

    isClusterHead = (randomValue < threshold);

    EV << "Node " << nodeId
       << " CH election: thr=" << threshold
       << " rand=" << randomValue
       << " → isCH=" << isClusterHead << "\n";
}

void Leach::sendAdvertisement()
{
    NetworkPacket *adv = new NetworkPacket("ADV");
    adv->setSourceAddr(nodeId);
    adv->setDestAddr(-1);  // broadcast
    adv->setPacketType("ADV");
    adv->setByteLength(25);

    sendToLowerLayer(adv);

    EV << "Node " << nodeId << " broadcasting CH advertisement\n";
}

void Leach::sendJoinRequest(int chId)
{
    NetworkPacket *join = new NetworkPacket("JOIN");
    join->setSourceAddr(nodeId);
    join->setDestAddr(chId);
    join->setPacketType("JOIN");
    join->setByteLength(25);

    sendToLowerLayer(join);

    EV << "Node " << nodeId << " joining CH " << chId << "\n";
}

void Leach::sendSchedule()
{
    for (int memberId : clusterMembers)
    {
        NetworkPacket *sched = new NetworkPacket("SCHEDULE");
        sched->setSourceAddr(nodeId);
        sched->setDestAddr(memberId);
        sched->setPacketType("SCHEDULE");
        sched->setByteLength(30);

        sendToLowerLayer(sched);
    }

    state = STEADY_STATE;

    EV << "CH " << nodeId << " sent schedule to " << clusterMembers.size() << " members\n";
}

double Leach::calculateDistance(int a, int b)
{
    // Simplified distance model for WSN
    return uniform(20, 100);
}

cModule* Leach::getNodeById(int id)
{
    return getParentModule()->getParentModule()->getSubmodule("host", id);
}

void Leach::sendToLowerLayer(cMessage *msg)
{
    send(msg, "lowerLayerOut");
}

void Leach::sendToUpperLayer(cMessage *msg)
{
    send(msg, "upperLayerOut");
}

void Leach::finish()
{
    recordScalar("isClusterHead", isClusterHead);
    recordScalar("finalClusterHead", isClusterHead ? 1 : 0);
}
