package wsn_group5.simulations;

simple RoutingLayer
{
    parameters:
        string routingProtocol;
    gates:
        input upperLayerIn;
        output upperLayerOut;

        input lowerLayerIn;
        output lowerLayerOut;

    @display("i=block/routing");
}
