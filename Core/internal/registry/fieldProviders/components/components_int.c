#include "components_int.h"

#include <assert.h>

#include "ECS/entities/entities_int.h"
#include "registry/registry_int.h"

void* iOCT_component_get(iOCT_entityContext* context, OCT_index entityIndex, OCT_index componentTypeIndex) {	// actual access logic
    OCT_index* entityBase = iOCT_entity_get(context, entityIndex);
    OCT_index* componentIndexBase = entityBase + componentTypeIndex;
    OCT_index componentIndex = *componentIndexBase;

    // printf("Component index: %zu\n", componentIndex);

    if (componentIndex == OCT_INDEX_NULL) {
        return NULL;
    }

    eOCT_pool* componentPool = iOCT_context_getComponentPool(context, componentTypeIndex);
    void* dataLoc = eOCT_pool_access(componentPool, componentIndex, 0);
    return dataLoc;
}

OCT_index* iOCT_component_getEntitySlot(iOCT_entityContext* context, OCT_index entityIndex, eOCT_componentKey component) { // __NOTE__ copied into eOCT_component_getField, maybe fix
    if (!context) {
        OCT_ERROR_LOG(OCT_EXIT_REFERENCE_DOES_NOT_EXIST, "Bad context ID");
    }
    OCT_index* entityBase = iOCT_entity_get(context, entityIndex);
    OCT_index* componentSlot = entityBase + component.componentTypeIndex;

    return componentSlot;
}

void iOCT_component_register(eOCT_componentDescription* componentDesc) {
    OCT_index componentIndex;
    eOCT_componentDescription* registryEntry = (eOCT_componentDescription*)eOCT_pool_addEntryNew(&iOCT_registry_inst.components, componentDesc, &componentIndex);	// copy into registry dense array
    componentDesc->componentTypeIndex_reg = componentIndex;	// update the systemDescription of its component's index
    registryEntry->componentTypeIndex_reg = componentIndex;

    if (componentDesc->keyDestination) {
        eOCT_componentKey key = {
            .name = componentDesc->name,
            .componentTypeIndex = componentDesc->componentTypeIndex_reg,
            .entityHandleValueOffset = componentDesc->entityHandleValueOffset
        };
        *componentDesc->keyDestination = key;
    }
    else {
        OCT_ERROR_LOG(OCT_ERR_NOT_PROVIDED, "Key storage location not provided, component cannot be accessed without a key.");
    }
}