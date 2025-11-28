#include "Pegasis.h"

Define_Module(Pegasis);

Pegasis::Pegasis()
{
    chainUpdateTimer = nullptr;
    transmitTimer = nullptr;

    chainFormed = false;
    myPositionInChain = -1;
    chainLeader = -1;
    leftNeighbor = -1;
    rightNeighbor = -1;
    currentRound = 0;
}

Pegasis::~Pegasis()
{
    cancelAndDelete(chainUpdateTimer);
    cancelAndDelete(transmitTimer);
}

void Pegasis::initialize()
{
    nodeId = getIndex();

    chainUpdateInterval = par("chainUpdateInterval");

    chainUpdateTimer = new cMessage("chainUpdate");
    transmitTimer = new cMessage("transmit");

    // Initial chain formation
    scheduleAt(simTime() + uniform(0, 0.5), chainUpdateTimer);

    EV << "PEGASIS initialized at node " << nodeId << "\n";
}

void Pegasis::handleMessage(cMessage *msg)
{
    if (msg->isSelfMessage())
    {
        if (msg == chainUpdateTimer)
        {
            formChain();
            scheduleAt(simTime() + chainUpdateInterval, chainUpdateTimer);
        }
        else if (msg == transmitTimer)
        {
            // scheduled sending
        }
        return;
    }

    // Normal packet processing
    NetworkPacket *pkt = check_and_cast<NetworkPacket*>(msg);

    EnergyModule *energy = check_and_cast<EnergyModule*>(getParentModule()->getSubmodule("energy"));
    energy->setState(EnergyModule::RX);

    const std::string &type = pkt->getPacketType();

    if (type == "DATA")
    {
        if (nodeId == chainLeader)
        {
            // Leader sends to BS
            pkt->setDestAddr(-1);
            pkt->setSourceAddr(nodeId);
            sendToLowerLayer(pkt);
        }
        else
        {
            transmitInChain(pkt);
        }
    }
    else
    {
        delete pkt;
    }
}

void Pegasis::formChain()
{
    chain = greedyChainFormation();

    // Find my position
    myPositionInChain = -1;
    for (size_t i = 0; i < chain.size(); i++)
    {
        if (chain[i] == nodeId)
        {
            myPositionInChain = i;
            break;
        }
    }

    // Set neighbors
    leftNeighbor = (myPositionInChain > 0) ? chain[myPositionInChain - 1] : -1;
    rightNeighbor = (myPositionInChain < (int)chain.size() - 1) ? chain[myPositionInChain + 1] : -1;

    chainFormed = true;

    selectLeader();
}

std::vector<int> Pegasis::greedyChainFormation()
{
    std::vector<int> result;
    std::set<int> unvisited;

    cModule *network = getParentModule();
    int numNodes = network->par("numNodes");

    for (int i = 0; i < numNodes; i++)
    {
        cModule *n = network->getSubmodule("node", i);
        if (n)
        {
            EnergyModule *e = check_and_cast<EnergyModule*>(n->getSubmodule("energy"));
            if (!e->isDepleted())
            {
                unvisited.insert(i);
            }
        }
    }

    if (unvisited.empty()) return result;

    int cur = *unvisited.begin();
    result.push_back(cur);
    unvisited.erase(cur);

    while (!unvisited.empty())
    {
        double minD = 1e9;
        int nearest = -1;

        for (int cand : unvisited)
        {
            double dist = calculateDistance(cur, cand);
            if (dist < minD)
            {
                minD = dist;
                nearest = cand;
            }
        }

        if (nearest == -1) break;

        result.push_back(nearest);
        unvisited.erase(nearest);
        cur = nearest;
    }

    return result;
}

void Pegasis::selectLeader()
{
    currentRound++;

    if (chain.empty()) return;

    int leaderIndex = currentRound % chain.size();
    chainLeader = chain[leaderIndex];

    // Ensure leader has energy
    cModule *leaderNode = getNodeById(chainLeader);
    EnergyModule *e = check_and_cast<EnergyModule*>(leaderNode->getSubmodule("energy"));
    if (e->isDepleted())
    {
        for (int nid : chain)
        {
            cModule *n = getNodeById(nid);
            EnergyModule *en = check_and_cast<EnergyModule*>(n->getSubmodule("energy"));
            if (!en->isDepleted())
            {
                chainLeader = nid;
                break;
            }
        }
    }

    EV << "PEGASIS leader = " << chainLeader << " in round " << currentRound << "\n";
}

void Pegasis::transmitInChain(NetworkPacket *pkt)
{
    int nextHop = -1;

    if (myPositionInChain == -1)
    {
        // Not in chain → send directly to BS
        pkt->setDestAddr(-1);
        sendToLowerLayer(pkt);
        return;
    }

    // Find leader position
    int leaderPos = -1;
    for (size_t i = 0; i < chain.size(); i++)
        if (chain[i] == chainLeader) leaderPos = i;

    // Decide direction
    if (myPositionInChain < leaderPos)
        nextHop = rightNeighbor;
    else if (myPositionInChain > leaderPos)
        nextHop = leftNeighbor;
    else
    {
        // I am leader
        pkt->setDestAddr(-1);
        sendToLowerLayer(pkt);
        return;
    }

    pkt->setDestAddr(nextHop);
    pkt->setHopCount(pkt->getHopCount() + 1);

    sendToLowerLayer(pkt);
}

double Pegasis::calculateDistance(int a, int b)
{
    return uniform(20, 100);   // simplified
}

cModule *Pegasis::getNodeById(int id)
{
    return getParentModule()->getSubmodule("node", id);
}


void Pegasis::sendToLowerLayer(cMessage *msg)
{
    send(msg, "lowerLayerOut");
}

void Pegasis::sendToUpperLayer(cMessage *msg)
{
    send(msg, "upperLayerOut");
}
