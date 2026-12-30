#include "registry/fields/fields_eng.h"
#include "registry/fields/fields_int.h"

#include "registry/registry_eng.h"
#include "registry/registry_int.h"

#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <inttypes.h>
#include <assert.h>
#include <stdarg.h>
#include <stdlib.h>

#include "ECS/ECS_int.h"
#include "ECS/entityContexts/entityContexts_int.h"
#include "utilities/utilities_eng.h"
#include "layout/systems.h"

eOCT_pool eOCT_generateFieldDescriptionPool(OCT_index total, eOCT_fieldDescription description1, ...) {
	if (total < 1) {
		OCT_ERROR_LOG(OCT_WARNING_IMPROPER, "Directly pass empty pool if no fields are provided");
		return eOCT_POOL_EMPTY;
	}
	va_list args;
	va_start(args, description1);

	eOCT_pool pool = eOCT_pool_open(OCT_ID_REGISTRY, total, sizeof(eOCT_fieldDescription));
	bool end = false;
	OCT_index processed = 0;
	eOCT_fieldDescription newRequest = description1;
	while (!end && processed < total) {
		if (strcmp(newRequest.name, eOCT_END_FIELDS.name) == 0) { // checks for END flag
			end = true;

			if (processed != total) {										// END flag should be after all requests are processed
				OCT_ERROR_LOG(OCT_EXIT_INVALID_ARGUMENT, "Less fields provided than expected");
				return pool;
			}
		} else {
			eOCT_pool_addEntryNew(&pool, &newRequest, NULL);
			processed++;
			newRequest = va_arg(args, eOCT_fieldDescription);
		}
	}
	eOCT_fieldDescription expectedEnd = newRequest;	// most recent: either the END flag or error
	if (strcmp(expectedEnd.name, eOCT_END_FIELDS.name) != 0) {
		OCT_ERROR_LOG(OCT_EXIT_INVALID_ARGUMENT, "END flag not found");
		return pool;
	}

	va_end(args);
	return pool;
}

eOCT_pool eOCT_generateFieldRequestPool(OCT_index total, eOCT_fieldRequest request1, ...) {
	if (total < 1) {
		OCT_ERROR_LOG(OCT_WARNING_IMPROPER, "Directly pass empty pool if no fields are requested");
		return eOCT_POOL_EMPTY;
	}
	va_list args;
	va_start(args, request1);

	eOCT_pool pool = eOCT_pool_open(OCT_ID_REGISTRY, total, sizeof(eOCT_fieldRequest));
	bool end = false;
	OCT_index processed = 0;
	eOCT_fieldRequest newRequest = request1;
	while (!end && processed < total) {
		if (strcmp(newRequest.name, eOCT_END_REQUESTS.name) == 0) { // checks for END flag
			end = true;

			if (processed != total) {										// END flag should be after all requests are processed
				OCT_ERROR_LOG(OCT_EXIT_INVALID_ARGUMENT, "Less fields provided than expected");
				return pool;
			}
		} else {
			eOCT_pool_addEntryNew(&pool, &newRequest, NULL);
			processed++;
			newRequest = va_arg(args, eOCT_fieldRequest);
		}
	}
	eOCT_fieldRequest expectedEnd = newRequest;	// most recent: either the END flag or error
	if (strcmp(expectedEnd.name, eOCT_END_REQUESTS.name) != 0) {
		OCT_ERROR_LOG(OCT_EXIT_INVALID_ARGUMENT, "END flag not found");
		return pool;
	}

	va_end(args);
	return pool;
}

void* eOCT_field_read(eOCT_fieldTicket fieldTicket, OCT_index entryIndex, OCT_global contextHandle) {
	eOCT_pool* sourcePool;
	OCT_index actualIndex;
	if (fieldTicket.global && fieldTicket.globalPool) {
		sourcePool = fieldTicket.globalPool;
	}
	else {
		sourcePool = iOCT_field_getSourcePool(contextHandle, fieldTicket);
	}

	if (fieldTicket.providerType == eOCT_FIELDPROVIDER_SINGLE) {
		actualIndex = fieldTicket.providerTypeIndex;
	}
	else if (entryIndex == OCT_INDEX_NULL) {
		OCT_ERROR_LOG(OCT_EXIT_SOURCE_MISMATCH, "Provided no entry index for a field from a non-SINGLE source");
		return NULL;
	}
	else {
		actualIndex = entryIndex;
	}
	void* fieldLoc = eOCT_pool_access(sourcePool, actualIndex, fieldTicket.offsetFromStruct);
	return fieldLoc;
}

// void* TEMP_OCT_FIELDS_RESERVE_WRITE_ADDRESS() {
// 	void* writerLoc = malloc(sizeof(void*));	// writerLoc is the address of a void*
// 	memset(writerLoc, 0, sizeof(void*));	// wipe writerLoc
// 	return writerLoc;
// }

void* TEMP_OCT_field_startWrite(eOCT_fieldTicket ticket) {
	assert(ticket.global && ticket.providerType == eOCT_FIELDPROVIDER_SINGLE);
	assert(iOCT_registry_inst.TEMP_OCT_WRITER == (void*)0);

	iOCT_registry_inst.TEMP_OCT_WRITER = eOCT_field_read(ticket, 0, OCT_GLOBAL_NULL);
	return iOCT_registry_inst.TEMP_OCT_WRITER;
}

void TEMP_OCT_field_endWrite(eOCT_fieldTicket ticket, void* dataLoc) {
	assert(dataLoc == iOCT_registry_inst.TEMP_OCT_WRITER);

	if (ticket.providerOnWriteCallback) {
		ticket.providerOnWriteCallback(dataLoc);
	}

	iOCT_registry_inst.TEMP_OCT_WRITER = (void*)0;	// clear the writer after calling onWrite to protect against chain writes (for now)
}

eOCT_fieldRequest eOCT_field_requestRead(const char* name, eOCT_dataTypes type, eOCT_fieldProvider providerType, bool global, bool optional, eOCT_fieldTicket* ticketDestination) {
	if ((providerType == eOCT_FIELDPROVIDER_COMPONENT && global) ||
		(providerType == eOCT_FIELDPROVIDER_EVENT) ||
		(providerType == eOCT_FIELDPROVIDER_DATAPOOL)) {
		OCT_ERROR_LOG(OCT_EXIT_INVALID_ARGUMENT, "Invalid combination of READ request provider, access level, and scope");
	}

	eOCT_fieldRequest request = {
		.name = name,
		.providerType = providerType,
		.optional = optional,
		.type = type,
		.access = eOCT_FIELD_ACCESS_READ,
		.ticketDestination = ticketDestination,
		.subscriptionCallback_opt = (void*)0
	};
	return request;
}

eOCT_fieldRequest eOCT_field_requestWrite(const char* name, eOCT_dataTypes type, eOCT_fieldProvider providerType, bool global, bool optional, eOCT_fieldTicket* ticketDestination) {
	if ((providerType == eOCT_FIELDPROVIDER_COMPONENT && global) ||
		(providerType == eOCT_FIELDPROVIDER_EVENT) ||
		(providerType == eOCT_FIELDPROVIDER_DATAPOOL)) {
		OCT_ERROR_LOG(OCT_EXIT_INVALID_ARGUMENT, "Invalid combination of WRITE request provider, access level, and scope");
	}

	eOCT_fieldRequest request = {
		.name = name,
		.providerType = providerType,
		.optional = optional,
		.type = type,
		.access = eOCT_FIELD_ACCESS_WRITE,
		.ticketDestination = ticketDestination,
		.subscriptionCallback_opt = (void*)0
	};
	return request;
}

eOCT_fieldRequest eOCT_field_requestSubscribe(const char* name, eOCT_dataTypes type, eOCT_fieldProvider providerType, bool global, bool optional, eOCT_fieldTicket* ticketDestination, eOCT_providerCallback callback) {
	if ((providerType == eOCT_FIELDPROVIDER_COMPONENT && global) ||
		(providerType == eOCT_FIELDPROVIDER_DATAPOOL) ){
		OCT_ERROR_LOG(OCT_EXIT_INVALID_ARGUMENT, "Invalid combination of SUBSCRIBE request provider, access level, and scope");
	}
	assert(callback && "Callback not provided");

	eOCT_fieldRequest request = {
		.name = name,
		.providerType = providerType,
		.optional = optional,
		.type = type,
		.access = eOCT_FIELD_ACCESS_SUBSCRIBE,
		.ticketDestination = ticketDestination,
		.subscriptionCallback_opt = callback
	};
	return request;
}