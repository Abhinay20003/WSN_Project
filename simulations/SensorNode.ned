package wsn_group5.simulations;

simple SensorNode
{
    parameters:
        @display("i=device/sensor");

        double packetInterval @unit(s);
        int payloadBytes;
        double startTime @unit(s) = default(1s);

        string routingProtocol;

        double initialEnergy @unit(J);
        double txCurrent @unit(mA);
        double rxCurrent @unit(mA);
        double sleepCurrent @unit(mA);
        double voltage @unit(V);

    gates:
        input radioIn;
        output radioOut;

    submodules:
        app: SensorApp {
            parameters:
                packetInterval = parent.packetInterval;
                payloadBytes = parent.payloadBytes;
                startTime = parent.startTime;
        }

        routing: RoutingLayer {
            parameters:
                routingProtocol = parent.routingProtocol;
        }

        energy: EnergyModule {
            parameters:
                initialEnergy = parent.initialEnergy;
                txCurrent = parent.txCurrent;
                rxCurrent = parent.rxCurrent;
                sleepCurrent = parent.sleepCurrent;
                voltage = parent.voltage;
        }

    connections allowunconnected:
        app.lowerLayerOut --> routing.upperLayerIn;
        routing.upperLayerOut --> app.lowerLayerIn;

        routing.lowerLayerOut --> radioOut;
        radioIn --> routing.lowerLayerIn;
}
