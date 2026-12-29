#pragma once
#include "registry/types_eng.h"

#include "registry/dataTypes_eng.h"
#include "layout/types.h"
#include "utilities/utilities_eng.h"

#define eOCT_END_FIELDS ((eOCT_fieldDescription){.name = "FIELD_DESCRIPTION_END"})
#define eOCT_END_REQUESTS ((eOCT_fieldRequest){.name = "FIELD_REQUEST_END"})

typedef void (*eOCT_fieldTrigger)(void* ptrToUpdated);

struct eOCT_fieldDescription {
    const char* name;
    eOCT_dataTypes type;	// standard field types defined in fields.h
    size_t offset;			// offset from the start of the component struct
    eOCT_fieldProvider providerType;
    eOCT_fieldTrigger providerOnWriteCallback_opt;

    OCT_index providerIndex_reg;
    bool global_reg;
};

struct eOCT_fieldRequest {
    const char* name;
    eOCT_dataTypes type;
    eOCT_fieldTicket* ticketCache;
    eOCT_fieldProvider providerType;
    bool optional;
    const char* groupName_opt;

    OCT_index providerIndex_reg;
    size_t fieldOffset_reg;
    bool global_reg;
    bool fulfilled_reg;
    int groupStatus_reg;
};

struct eOCT_fieldTicket {
    const char* name;		// for debugging
    eOCT_dataTypes type;
    size_t offsetFromStruct;
    eOCT_fieldProvider providerType;
    OCT_index providerTypeIndex;

    bool global;
    eOCT_pool* globalPool;

    eOCT_fieldTrigger onWrite;
};

struct eOCT_requestGroup {
    eOCT_pool fieldRequests;
    eOCT_fieldProvider providerType;
    OCT_index providerIndex_reg;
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


