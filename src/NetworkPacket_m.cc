//
// Generated file, do not edit! Created by opp_msgtool 6.3 from NetworkPacket.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include <type_traits>
#include "NetworkPacket_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

Register_Class(NetworkPacket)

NetworkPacket::NetworkPacket(const char *name, short kind) : ::omnetpp::cPacket(name, kind)
{
}

NetworkPacket::NetworkPacket(const NetworkPacket& other) : ::omnetpp::cPacket(other)
{
    copy(other);
}

NetworkPacket::~NetworkPacket()
{
}

NetworkPacket& NetworkPacket::operator=(const NetworkPacket& other)
{
    if (this == &other) return *this;
    ::omnetpp::cPacket::operator=(other);
    copy(other);
    return *this;
}

void NetworkPacket::copy(const NetworkPacket& other)
{
    this->sourceAddr = other.sourceAddr;
    this->destAddr = other.destAddr;
    this->sequenceNumber = other.sequenceNumber;
    this->payloadSize = other.payloadSize;
    this->creationTime = other.creationTime;
    this->hopCount = other.hopCount;
    this->isClusterHead_ = other.isClusterHead_;
    this->clusterHeadId = other.clusterHeadId;
    this->packetType = other.packetType;
}

void NetworkPacket::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cPacket::parsimPack(b);
    doParsimPacking(b,this->sourceAddr);
    doParsimPacking(b,this->destAddr);
    doParsimPacking(b,this->sequenceNumber);
    doParsimPacking(b,this->payloadSize);
    doParsimPacking(b,this->creationTime);
    doParsimPacking(b,this->hopCount);
    doParsimPacking(b,this->isClusterHead_);
    doParsimPacking(b,this->clusterHeadId);
    doParsimPacking(b,this->packetType);
}

void NetworkPacket::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cPacket::parsimUnpack(b);
    doParsimUnpacking(b,this->sourceAddr);
    doParsimUnpacking(b,this->destAddr);
    doParsimUnpacking(b,this->sequenceNumber);
    doParsimUnpacking(b,this->payloadSize);
    doParsimUnpacking(b,this->creationTime);
    doParsimUnpacking(b,this->hopCount);
    doParsimUnpacking(b,this->isClusterHead_);
    doParsimUnpacking(b,this->clusterHeadId);
    doParsimUnpacking(b,this->packetType);
}

int NetworkPacket::getSourceAddr() const
{
    return this->sourceAddr;
}

void NetworkPacket::setSourceAddr(int sourceAddr)
{
    this->sourceAddr = sourceAddr;
}

int NetworkPacket::getDestAddr() const
{
    return this->destAddr;
}

void NetworkPacket::setDestAddr(int destAddr)
{
    this->destAddr = destAddr;
}

int NetworkPacket::getSequenceNumber() const
{
    return this->sequenceNumber;
}

void NetworkPacket::setSequenceNumber(int sequenceNumber)
{
    this->sequenceNumber = sequenceNumber;
}

int NetworkPacket::getPayloadSize() const
{
    return this->payloadSize;
}

void NetworkPacket::setPayloadSize(int payloadSize)
{
    this->payloadSize = payloadSize;
}

omnetpp::simtime_t NetworkPacket::getCreationTime() const
{
    return this->creationTime;
}

void NetworkPacket::setCreationTime(omnetpp::simtime_t creationTime)
{
    this->creationTime = creationTime;
}

int NetworkPacket::getHopCount() const
{
    return this->hopCount;
}

void NetworkPacket::setHopCount(int hopCount)
{
    this->hopCount = hopCount;
}

bool NetworkPacket::isClusterHead() const
{
    return this->isClusterHead_;
}

void NetworkPacket::setIsClusterHead(bool isClusterHead)
{
    this->isClusterHead_ = isClusterHead;
}

int NetworkPacket::getClusterHeadId() const
{
    return this->clusterHeadId;
}

void NetworkPacket::setClusterHeadId(int clusterHeadId)
{
    this->clusterHeadId = clusterHeadId;
}

const char * NetworkPacket::getPacketType() const
{
    return this->packetType.c_str();
}

void NetworkPacket::setPacketType(const char * packetType)
{
    this->packetType = packetType;
}

class NetworkPacketDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_sourceAddr,
        FIELD_destAddr,
        FIELD_sequenceNumber,
        FIELD_payloadSize,
        FIELD_creationTime,
        FIELD_hopCount,
        FIELD_isClusterHead,
        FIELD_clusterHeadId,
        FIELD_packetType,
    };
  public:
    NetworkPacketDescriptor();
    virtual ~NetworkPacketDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(NetworkPacketDescriptor)

NetworkPacketDescriptor::NetworkPacketDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(NetworkPacket)), "omnetpp::cPacket")
{
    propertyNames = nullptr;
}

NetworkPacketDescriptor::~NetworkPacketDescriptor()
{
    delete[] propertyNames;
}

bool NetworkPacketDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<NetworkPacket *>(obj)!=nullptr;
}

const char **NetworkPacketDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *NetworkPacketDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int NetworkPacketDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 9+base->getFieldCount() : 9;
}

unsigned int NetworkPacketDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_sourceAddr
        FD_ISEDITABLE,    // FIELD_destAddr
        FD_ISEDITABLE,    // FIELD_sequenceNumber
        FD_ISEDITABLE,    // FIELD_payloadSize
        FD_ISEDITABLE,    // FIELD_creationTime
        FD_ISEDITABLE,    // FIELD_hopCount
        FD_ISEDITABLE,    // FIELD_isClusterHead
        FD_ISEDITABLE,    // FIELD_clusterHeadId
        FD_ISEDITABLE,    // FIELD_packetType
    };
    return (field >= 0 && field < 9) ? fieldTypeFlags[field] : 0;
}

const char *NetworkPacketDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "sourceAddr",
        "destAddr",
        "sequenceNumber",
        "payloadSize",
        "creationTime",
        "hopCount",
        "isClusterHead",
        "clusterHeadId",
        "packetType",
    };
    return (field >= 0 && field < 9) ? fieldNames[field] : nullptr;
}

int NetworkPacketDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "sourceAddr") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "destAddr") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "sequenceNumber") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "payloadSize") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "creationTime") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "hopCount") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "isClusterHead") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "clusterHeadId") == 0) return baseIndex + 7;
    if (strcmp(fieldName, "packetType") == 0) return baseIndex + 8;
    return base ? base->findField(fieldName) : -1;
}

const char *NetworkPacketDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_sourceAddr
        "int",    // FIELD_destAddr
        "int",    // FIELD_sequenceNumber
        "int",    // FIELD_payloadSize
        "omnetpp::simtime_t",    // FIELD_creationTime
        "int",    // FIELD_hopCount
        "bool",    // FIELD_isClusterHead
        "int",    // FIELD_clusterHeadId
        "string",    // FIELD_packetType
    };
    return (field >= 0 && field < 9) ? fieldTypeStrings[field] : nullptr;
}

const char **NetworkPacketDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *NetworkPacketDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int NetworkPacketDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    NetworkPacket *pp = omnetpp::fromAnyPtr<NetworkPacket>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void NetworkPacketDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    NetworkPacket *pp = omnetpp::fromAnyPtr<NetworkPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'NetworkPacket'", field);
    }
}

const char *NetworkPacketDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    NetworkPacket *pp = omnetpp::fromAnyPtr<NetworkPacket>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string NetworkPacketDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    NetworkPacket *pp = omnetpp::fromAnyPtr<NetworkPacket>(object); (void)pp;
    switch (field) {
        case FIELD_sourceAddr: return long2string(pp->getSourceAddr());
        case FIELD_destAddr: return long2string(pp->getDestAddr());
        case FIELD_sequenceNumber: return long2string(pp->getSequenceNumber());
        case FIELD_payloadSize: return long2string(pp->getPayloadSize());
        case FIELD_creationTime: return simtime2string(pp->getCreationTime());
        case FIELD_hopCount: return long2string(pp->getHopCount());
        case FIELD_isClusterHead: return bool2string(pp->isClusterHead());
        case FIELD_clusterHeadId: return long2string(pp->getClusterHeadId());
        case FIELD_packetType: return oppstring2string(pp->getPacketType());
        default: return "";
    }
}

void NetworkPacketDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    NetworkPacket *pp = omnetpp::fromAnyPtr<NetworkPacket>(object); (void)pp;
    switch (field) {
        case FIELD_sourceAddr: pp->setSourceAddr(string2long(value)); break;
        case FIELD_destAddr: pp->setDestAddr(string2long(value)); break;
        case FIELD_sequenceNumber: pp->setSequenceNumber(string2long(value)); break;
        case FIELD_payloadSize: pp->setPayloadSize(string2long(value)); break;
        case FIELD_creationTime: pp->setCreationTime(string2simtime(value)); break;
        case FIELD_hopCount: pp->setHopCount(string2long(value)); break;
        case FIELD_isClusterHead: pp->setIsClusterHead(string2bool(value)); break;
        case FIELD_clusterHeadId: pp->setClusterHeadId(string2long(value)); break;
        case FIELD_packetType: pp->setPacketType((value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'NetworkPacket'", field);
    }
}

omnetpp::cValue NetworkPacketDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    NetworkPacket *pp = omnetpp::fromAnyPtr<NetworkPacket>(object); (void)pp;
    switch (field) {
        case FIELD_sourceAddr: return pp->getSourceAddr();
        case FIELD_destAddr: return pp->getDestAddr();
        case FIELD_sequenceNumber: return pp->getSequenceNumber();
        case FIELD_payloadSize: return pp->getPayloadSize();
        case FIELD_creationTime: return pp->getCreationTime().dbl();
        case FIELD_hopCount: return pp->getHopCount();
        case FIELD_isClusterHead: return pp->isClusterHead();
        case FIELD_clusterHeadId: return pp->getClusterHeadId();
        case FIELD_packetType: return pp->getPacketType();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'NetworkPacket' as cValue -- field index out of range?", field);
    }
}

void NetworkPacketDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    NetworkPacket *pp = omnetpp::fromAnyPtr<NetworkPacket>(object); (void)pp;
    switch (field) {
        case FIELD_sourceAddr: pp->setSourceAddr(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_destAddr: pp->setDestAddr(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_sequenceNumber: pp->setSequenceNumber(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_payloadSize: pp->setPayloadSize(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_creationTime: pp->setCreationTime(value.doubleValue()); break;
        case FIELD_hopCount: pp->setHopCount(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_isClusterHead: pp->setIsClusterHead(value.boolValue()); break;
        case FIELD_clusterHeadId: pp->setClusterHeadId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_packetType: pp->setPacketType(value.stringValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'NetworkPacket'", field);
    }
}

const char *NetworkPacketDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr NetworkPacketDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    NetworkPacket *pp = omnetpp::fromAnyPtr<NetworkPacket>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void NetworkPacketDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    NetworkPacket *pp = omnetpp::fromAnyPtr<NetworkPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'NetworkPacket'", field);
    }
}

namespace omnetpp {

}  // namespace omnetpp

