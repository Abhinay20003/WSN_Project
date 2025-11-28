#ifndef __WSN_ROUTINGLAYER_H
#define __WSN_ROUTINGLAYER_H

#include <omnetpp.h>
#include "Leach.h"
#include "Pegasis.h"

using namespace omnetpp;

class RoutingLayer : public cSimpleModule
{
  private:
    cGate *upperIn;
    cGate *upperOut;
    cGate *lowerIn;
    cGate *lowerOut;

    std::string protocolName;
    cSimpleModule *protocolModule;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;

  public:
    RoutingLayer();
    virtual ~RoutingLayer();
};

#endif
