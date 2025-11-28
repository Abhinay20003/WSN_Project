// File: src/SensorApp.h
#ifndef __WSN_SENSORAPP_H
#define __WSN_SENSORAPP_H

#include <omnetpp.h>

using namespace omnetpp;

class SensorApp : public cSimpleModule
{
  private:
    cGate *lowerLayerOutGate;
    cGate *lowerLayerInGate;

    simtime_t packetInterval;
    int payloadBytes;
    simtime_t startTime;

    int sequenceNumber;
    long packetsSent;

    cMessage *sendTimer;

    static simsignal_t packetsSentSignal;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;

    void sendPacket();

  public:
    SensorApp();
    virtual ~SensorApp();
};

#endif
