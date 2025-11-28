#ifndef __WSN_LEACH_H
#define __WSN_LEACH_H

#include <omnetpp.h>
#include "NetworkPacket_m.h"
#include "EnergyModule.h"

using namespace omnetpp;

class Leach : public cSimpleModule
{
  private:
    int nodeId;
    bool isClusterHead;
    int myClusterHead;
    int currentRound;

    double clusterHeadProbability;
    simtime_t roundDuration;

    enum State { IDLE, ADVERTISEMENT, STEADY_STATE };
    State state;

    cMessage *roundTimer;
    cMessage *advertisementTimer;
    cMessage *scheduleTimer;

    std::set<int> clusterMembers;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;

    void startNewRound();
    void electClusterHead();
    void sendAdvertisement();
    void sendJoinRequest(int chId);
    void sendSchedule();
    double calculateDistance(int a, int b);

    cModule *getNodeById(int id);
    void sendToLowerLayer(cMessage *msg);
    void sendToUpperLayer(cMessage *msg);

  public:
    Leach();
    virtual ~Leach();
};

#endif
