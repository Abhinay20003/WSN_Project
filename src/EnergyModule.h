// File: src/EnergyModule.h
#ifndef __WSN_ENERGYMODULE_H
#define __WSN_ENERGYMODULE_H

#include <omnetpp.h>

using namespace omnetpp;

class EnergyModule : public cSimpleModule
{
  public:
    enum EnergyState {
        SLEEP,
        TX,
        RX,
        IDLE
    };

  private:
    double residualEnergy;
    double initialEnergy;
    double txCurrent;
    double rxCurrent;
    double sleepCurrent;
    double voltage;

    EnergyState currentState;
    simtime_t lastUpdateTime;

    static simsignal_t residualEnergySignal;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    void updateEnergy();

  public:
    void setState(EnergyState newState);
    double getResidualEnergy();
    double getInitialEnergy() { return initialEnergy; }
    bool isDepleted();
    void consumeEnergy(double joules);
    double getEnergyPercentage();
};

#endif
