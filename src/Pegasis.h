#ifndef __WSN_PEGASIS_H
#define __WSN_PEGASIS_H

#include <omnetpp.h>
#include "NetworkPacket_m.h"
#include "EnergyModule.h"

using namespace omnetpp;

class Pegasis : public cSimpleModule
{
  private:
    int nodeId;

    bool chainFormed;
    int myPositionInChain;
    int chainLeader;
    int leftNeighbor;
    int rightNeighbor;

    int currentRound;

    std::vector<int> chain;

    simtime_t chainUpdateInterval;

    cMessage *chainUpdateTimer;
    cMessage *transmitTimer;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override {}

    // Helper methods
    void formChain();
    void selectLeader();
    void transmitInChain(NetworkPacket *pkt);

    std::vector<int> greedyChainFormation();

    double calculateDistance(int a, int b);
    cModule *getNodeById(int id);

    void sendToLowerLayer(cMessage *msg);
    void sendToUpperLayer(cMessage *msg);

  public:
    Pegasis();
    virtual ~Pegasis();
};

#endif
