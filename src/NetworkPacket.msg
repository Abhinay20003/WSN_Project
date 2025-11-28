// File: src/NetworkPacket.msg
packet NetworkPacket {
    int sourceAddr;
    int destAddr;
    int sequenceNumber;
    int payloadSize;
    simtime_t creationTime;
    int hopCount = 0;
    bool isClusterHead = false;
    int clusterHeadId = -1;
    string packetType = "DATA"; // DATA, ADV, JOIN, SCHEDULE, CHAIN
}