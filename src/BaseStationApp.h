// File: src/BaseStationApp.h
#ifndef __WSN_BASESTATIONAPP_H
#define __WSN_BASESTATIONAPP_H

#include <omnetpp.h>
#include <map>

using namespace omnetpp;

class BaseStationApp : public cSimpleModule
{
  private:
    cGate *lowerLayerOutGate;
    cGate *lowerLayerInGate;

    long packetsReceived;
    long totalPacketsSent;

    std::map<int, int> receivedFromNode;
    std::map<int, simtime_t> firstPacketTime;

    static simsignal_t packetsReceivedSignal;
    static simsignal_t endToEndDelaySignal;
    static simsignal_t pdrSignal;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;

  public:
    BaseStationApp();
    void setTotalPacketsSent(long total) { totalPacketsSent = total; }
};

#endif
