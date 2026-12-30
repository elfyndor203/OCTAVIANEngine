#pragma once
#include "registry/types_eng.h"

#include "registry/dataTypes_eng.h"
#include "layout/types.h"
#include "utilities/utilities_eng.h"

#define eOCT_END_FIELDS ((eOCT_fieldDescription){.name = "FIELD_DESCRIPTION_END"})
#define eOCT_END_REQUESTS ((eOCT_fieldRequest){.name = "FIELD_REQUEST_END"})

typedef enum eOCT_fieldAccess {
    eOCT_FIELD_ACCESS_READ,
    eOCT_FIELD_ACCESS_WRITE,    // includes read
    eOCT_FIELD_ACCESS_SUBSCRIBE // includes read
} eOCT_fieldAccess;

typedef void (*eOCT_providerCallback)(void* ptrToUpdated);
typedef void (*eOCT_subscriberCallback)(void* ptrToUpdated);

struct eOCT_fieldDescription {
    const char* name;
    eOCT_dataTypes type;	// standard field types defined in fields.h
    size_t offset;			// offset from the start of the component struct
    eOCT_fieldProvider providerType;
    eOCT_providerCallback providerUpdateCallback_opt;

    OCT_index providerIndex_reg;
    bool global_reg;    // determined by provider
    OCT_ID eventID_reg;
};

struct eOCT_fieldRequest {
    const char* name;
    eOCT_dataTypes type;
    eOCT_fieldProvider providerType;
    eOCT_fieldAccess access;
    bool optional;
    eOCT_fieldTicket* ticketDestination;

    eOCT_subscriberCallback subscriptionCallback_opt;

    OCT_index providerIndex_reg;
    size_t fieldOffset_reg;
    bool global_reg;
    bool fulfilled_reg;
};

struct eOCT_fieldTicket {
    const char* name;		// for debugging
    eOCT_dataTypes type;
    size_t offsetFromStruct;
    eOCT_fieldProvider providerType;
    OCT_index providerTypeIndex;

    bool global;
    eOCT_pool* globalPool;

    eOCT_providerCallback providerOnWriteCallback; // to call on write
};

///
/// @param total Total number of fields being declared
/// @param description1 List of declared fields
/// @param ... Pass eOCT_END_FIELDS to flag the end
/// @return An OCT pool of field descriptions for an eOCT_systemDescription
eOCT_pool eOCT_generateFieldDescriptionPool(OCT_index total, eOCT_fieldDescription description1, ...);

///
/// @param total Total number of fields being requested
/// @param request1 List of requested fields
/// @param ... Pass eOCT_END_REQUESTS to flag the end
/// @return An OCT pool of field descriptions for an eOCT_systemDescription
eOCT_pool eOCT_generateFieldRequestPool(OCT_index total, eOCT_fieldRequest request1, ...);

void* eOCT_field_read(eOCT_fieldTicket fieldTicket, OCT_index entryIndex, OCT_global contextHandle);

// void* TEMP_OCT_FIELDS_RESERVE_WRITE_ADDRESS();
void* TEMP_OCT_field_startWrite(eOCT_fieldTicket ticket);
void TEMP_OCT_field_endWrite(eOCT_fieldTicket ticket, void* dataLoc);

eOCT_fieldRequest eOCT_field_requestRead(const char* name, eOCT_dataTypes type, eOCT_fieldProvider providerType, bool global, bool optional, eOCT_fieldTicket* ticketDestination);
eOCT_fieldRequest eOCT_field_requestWrite(const char* name, eOCT_dataTypes type, eOCT_fieldProvider providerType, bool global, bool optional, eOCT_fieldTicket* ticketDestination);
eOCT_fieldRequest eOCT_field_requestSubscribe(const char* name, eOCT_dataTypes type, eOCT_fieldProvider providerType, bool global, bool optional, eOCT_fieldTicket* ticketDestination, eOCT_providerCallback callback);



