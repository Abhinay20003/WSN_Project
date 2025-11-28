package wsn_group5.simulations;

simple BaseStation
{
    parameters:
        @display("i=block/server");

    gates:
        input radioIn;
        output radioOut;

    submodules:
        app: BaseStationApp {
            @display("p=100,80");
        }

    connections allowunconnected:
        radioIn --> app.lowerLayerIn;
        app.lowerLayerOut --> radioOut;
}
