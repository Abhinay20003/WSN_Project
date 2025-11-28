// File: src/EnergyModule.cc
#include "EnergyModule.h"

Define_Module(EnergyModule);

simsignal_t EnergyModule::residualEnergySignal = registerSignal("residualEnergy");

void EnergyModule::initialize()
{
    residualEnergy = par("initialEnergy").doubleValue();
    initialEnergy = residualEnergy;
    txCurrent = par("txCurrent").doubleValue() / 1000.0;
    rxCurrent = par("rxCurrent").doubleValue() / 1000.0;
    sleepCurrent = par("sleepCurrent").doubleValue() / 1000.0;
    voltage = par("voltage").doubleValue();

    currentState = SLEEP;
    lastUpdateTime = simTime();

    emit(residualEnergySignal, residualEnergy);

    EV << "EnergyModule initialized: " << residualEnergy << " J\n";
}

void EnergyModule::handleMessage(cMessage *msg)
{
    delete msg;
}

void EnergyModule::updateEnergy()
{
    simtime_t now = simTime();
    double elapsed = (now - lastUpdateTime).dbl();

    if (elapsed <= 0) return;

    double current = sleepCurrent;
    switch (currentState) {
        case TX: current = txCurrent; break;
        case RX: current = rxCurrent; break;
        case SLEEP: current = sleepCurrent; break;
        case IDLE: current = sleepCurrent * 1.5; break;
    }

    double energyConsumed = current * voltage * elapsed;
    residualEnergy -= energyConsumed;

    if (residualEnergy < 0) residualEnergy = 0;

    lastUpdateTime = now;
    emit(residualEnergySignal, residualEnergy);
}

void EnergyModule::setState(EnergyState newState)
{
    updateEnergy();
    currentState = newState;
}

double EnergyModule::getResidualEnergy()
{
    updateEnergy();
    return residualEnergy;
}

bool EnergyModule::isDepleted()
{
    updateEnergy();
    return residualEnergy <= 0.001;
}

void EnergyModule::consumeEnergy(double joules)
{
    updateEnergy();
    residualEnergy -= joules;
    if (residualEnergy < 0) residualEnergy = 0;
    emit(residualEnergySignal, residualEnergy);
}

double EnergyModule::getEnergyPercentage()
{
    updateEnergy();
    if (initialEnergy <= 0) return 0;
    return (residualEnergy / initialEnergy) * 100.0;
}
