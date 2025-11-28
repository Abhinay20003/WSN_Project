package wsn_group5.simulations;

import inet.physicallayer.ieee802154.Ieee802154UwbIrRadioMedium;

network WsnNetwork
{
    parameters:
        int numNodes;
        @display("bgb=800,600");

    submodules:
        radioMedium: Ieee802154UwbIrRadioMedium {
            @display("p=100,50");
        }

        baseStation: BaseStation {
            @display("p=400,80");
        }

        node[numNodes]: SensorNode {
            @display("p=200,200");
        }

    connections allowunconnected:
        for i=0..numNodes-1 {
            node[i].radioOut --> radioMedium.radioIn++;
            radioMedium.radioOut++ --> node[i].radioIn;
        }

        baseStation.radioOut --> radioMedium.radioIn++;
        radioMedium.radioOut++ --> baseStation.radioIn;
}
