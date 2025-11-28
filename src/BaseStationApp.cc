// File: src/BaseStationApp.cc
#include "BaseStationApp.h"
#include "NetworkPacket_m.h"

Define_Module(BaseStationApp);

simsignal_t BaseStationApp::packetsReceivedSignal = registerSignal("packetsReceived");
simsignal_t BaseStationApp::endToEndDelaySignal = registerSignal("endToEndDelay");
simsignal_t BaseStationApp::pdrSignal = registerSignal("pdr");

BaseStationApp::BaseStationApp()
{
    lowerLayerOutGate = nullptr;
    lowerLayerInGate = nullptr;
    packetsReceived = 0;
    totalPacketsSent = 0;
}

void BaseStationApp::initialize()
{
    lowerLayerOutGate = gate("lowerLayerOut");
    lowerLayerInGate = gate("lowerLayerIn");

    packetsReceived = 0;
    totalPacketsSent = 0;

    EV << "BaseStationApp initialized\n";
}

void BaseStationApp::handleMessage(cMessage *msg)
{
    NetworkPacket *pkt = dynamic_cast<NetworkPacket*>(msg);

    if (pkt) {
        packetsReceived++;

        int sourceId = pkt->getSourceAddr();
        receivedFromNode[sourceId]++;

        simtime_t delay = simTime() - pkt->getCreationTime();

        emit(packetsReceivedSignal, packetsReceived);
        emit(endToEndDelaySignal, delay);

        EV << "BS received packet from node " << sourceId
           << ", delay=" << delay << "s, total=" << packetsReceived << "\n";
    }

    delete msg;
}

void BaseStationApp::finish()
{
    recordScalar("packetsReceived", packetsReceived);
    recordScalar("uniqueSourceNodes", (long)receivedFromNode.size());

    // Calculate PDR if we know total sent
    if (totalPacketsSent > 0) {
        double pdr = (double)packetsReceived / totalPacketsSent;
        recordScalar("pdr", pdr);
        emit(pdrSignal, pdr);
        EV << "Final PDR: " << pdr << " (" << packetsReceived
           << "/" << totalPacketsSent << ")\n";
    }
}
