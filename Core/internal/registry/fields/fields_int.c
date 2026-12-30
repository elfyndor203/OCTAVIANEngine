#include "fields_int.h"
#include "registry/fields/fields_eng.h"

#include <inttypes.h>

#include "ECS/entityContexts/entityContexts_int.h"
#include "registry/registry_int.h"

/// Get pool of any field ticket
/// @param contextHandle If avail
/// @param fieldTicket
/// @return
eOCT_pool* iOCT_field_getSourcePool(OCT_global contextHandle, eOCT_fieldTicket fieldTicket) {
    if (fieldTicket.global && fieldTicket.globalPool) {
        return fieldTicket.globalPool;
    }

    if (fieldTicket.providerType == eOCT_FIELDPROVIDER_COMPONENT) {
        iOCT_entityContext* context = iOCT_entityContext_get(contextHandle.objectID);
        eOCT_pool* componentPool = &((eOCT_pool*)context->components.array)[fieldTicket.providerTypeIndex];
        return componentPool;
    }

    if (fieldTicket.providerType == eOCT_FIELDPROVIDER_DATAPOOL) {
        OCT_ERROR_LOG(OCT_EXIT_NOT_YET_IMPLEMENTED, "Data pools are being updated\n");
        return NULL;
    }

    if (fieldTicket.providerType == eOCT_FIELDPROVIDER_EVENT) {
        OCT_ERROR_LOG(OCT_EXIT_NOT_YET_IMPLEMENTED, "Context events not yet implemented");
        return NULL;
    }

    if (fieldTicket.providerType == eOCT_FIELDPROVIDER_SINGLE) {
        OCT_ERROR_LOG(OCT_EXIT_NOT_YET_IMPLEMENTED, "Context singles are not yet implemented\n");
        return NULL;
    }

    return NULL;
}

OCT_index iOCT_field_registerMulti(eOCT_pool providedFields, OCT_ID systemID, OCT_index providerIndex, bool global) {
    if (eOCT_pool_isEmpty(providedFields)) {
        printf("%13c No public fields\n", ' ');
        return 0;
    }

    eOCT_fieldDescription* fieldArray = (eOCT_fieldDescription*)providedFields.array;
    eOCT_fieldDescription* field;
    eOCT_fieldDescription* fieldDestination;
    OCT_index fieldCtr = 0;
    for (fieldCtr = 0; fieldCtr < providedFields.count; fieldCtr++) {
        field = &fieldArray[fieldCtr];
        iOCT_field_register(field, fieldCtr, systemID, providerIndex, global);
    }

    printf("%13c Fields: %zu\n", ' ', providedFields.count);
    return fieldCtr;
}
void iOCT_field_register(eOCT_fieldDescription* field, OCT_index fieldNum, OCT_ID systemID, OCT_index providerIndex, bool global) {
    printf("%02"PRIu64".%02zu.%02zu| %4cField: %-15s | ", systemID, providerIndex, fieldNum, ' ', field->name);

    if (iOCT_registry_findField(field->name, NULL)) {	// check for duplicates
        printf("Failed: Field already exists\n");
        iOCT_registry_inst.success = false;
    }

    else {
        field->providerIndex_reg = providerIndex;
        field->global_reg = global;

        eOCT_fieldDescription* fieldDestination = (eOCT_fieldDescription*)eOCT_pool_addEntryOld(&iOCT_registry_inst.fields, NULL);	// add field to the registry
        *fieldDestination = *field;
        printf("Success\n");
    }
}