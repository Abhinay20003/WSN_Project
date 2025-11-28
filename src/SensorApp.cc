// File: src/SensorApp.cc
#include "SensorApp.h"
#include "NetworkPacket_m.h"
#include "EnergyModule.h"

Define_Module(SensorApp);

simsignal_t SensorApp::packetsSentSignal = registerSignal("packetsSent");

SensorApp::SensorApp()
{
    sendTimer = nullptr;
    lowerLayerOutGate = nullptr;
    lowerLayerInGate = nullptr;
    sequenceNumber = 0;
    packetsSent = 0;
}

SensorApp::~SensorApp()
{
    cancelAndDelete(sendTimer);
}

void SensorApp::initialize()
{
    lowerLayerOutGate = gate("lowerLayerOut");
    lowerLayerInGate = gate("lowerLayerIn");

    packetInterval = par("packetInterval");
    payloadBytes = par("payloadBytes");
    startTime = par("startTime");

    sequenceNumber = 0;
    packetsSent = 0;

    sendTimer = new cMessage("sendTimer");
    scheduleAt(simTime() + startTime, sendTimer);

    EV << "SensorApp initialized, nodeId=" << getParentModule()->getIndex() << "\n";
}

void SensorApp::handleMessage(cMessage *msg)
{
    if (msg == sendTimer) {
        // Check if node has energy
        EnergyModule *energy = check_and_cast<EnergyModule*>(
            getParentModule()->getSubmodule("energy"));

        if (!energy->isDepleted()) {
            sendPacket();
            scheduleAt(simTime() + packetInterval, sendTimer);
        } else {
            EV << "Node depleted, stopping transmission\n";
        }
    }
    else {
        delete msg;
    }
}

void SensorApp::sendPacket()
{
    NetworkPacket *pkt = new NetworkPacket("sensorData");
    pkt->setSourceAddr(getParentModule()->getIndex());
    pkt->setDestAddr(-1); // Base station
    pkt->setSequenceNumber(sequenceNumber++);
    pkt->setPayloadSize(payloadBytes);
    pkt->setCreationTime(simTime());
    pkt->setByteLength(payloadBytes + 20);
    pkt->setPacketType("DATA");

    send(pkt, lowerLayerOutGate);

    packetsSent++;
    emit(packetsSentSignal, packetsSent);
}

void SensorApp::finish()
{
    recordScalar("packetsSent", packetsSent);
}
