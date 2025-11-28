#include "RoutingLayer.h"

Define_Module(RoutingLayer);

RoutingLayer::RoutingLayer()
{
    protocolModule = nullptr;
}

RoutingLayer::~RoutingLayer()
{
}

void RoutingLayer::initialize()
{
    upperIn  = gate("upperLayerIn");
    upperOut = gate("upperLayerOut");
    lowerIn  = gate("lowerLayerIn");
    lowerOut = gate("lowerLayerOut");

    protocolName = par("routingProtocol").stdstringValue();

    if (protocolName == "wsn_group5.Leach")
        protocolModule = check_and_cast<cSimpleModule*>(createOne("wsn_group5.Leach"));
    else if (protocolName == "wsn_group5.Pegasis")
        protocolModule = check_and_cast<cSimpleModule*>(createOne("wsn_group5.Pegasis"));
    else
        throw cRuntimeError("Unknown routing protocol: %s", protocolName.c_str());

    protocolModule->finalizeParameters();
    protocolModule->setGateSize("upperLayerOut", 1);
    protocolModule->setGateSize("upperLayerIn", 1);
    protocolModule->setGateSize("lowerLayerOut", 1);
    protocolModule->setGateSize("lowerLayerIn", 1);

    protocolModule->buildInside();
    protocolModule->callInitialize();
}

void RoutingLayer::handleMessage(cMessage *msg)
{
    // From Application Layer → Protocol
    if (msg->getArrivalGate() == upperIn)
    {
        send(msg, protocolModule->gate("upperLayerIn"));
    }
    // From MAC/Radio → Protocol
    else if (msg->getArrivalGate() == lowerIn)
    {
        send(msg, protocolModule->gate("lowerLayerIn"));
    }
    // From Protocol going UP
    else if (msg->getArrivalGate() == protocolModule->gate("upperLayerOut"))
    {
        send(msg, upperOut);
    }
    // From Protocol going DOWN
    else if (msg->getArrivalGate() == protocolModule->gate("lowerLayerOut"))
    {
        send(msg, lowerOut);
    }
    else
    {
        delete msg;
    }
}
