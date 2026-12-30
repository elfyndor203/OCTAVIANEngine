#include "registry/fieldProviders/events_eng.h"

#include "OCT_Core_eng.h"

#include "registry/registry_int.h"

void iOCT_event_register(eOCT_eventDescription* eventDesc) {
    OCT_index eventIndex;
    eOCT_eventDescription* registryEntry;

    if (eventDesc->global) {
        registryEntry = (eOCT_eventDescription*)eOCT_pool_addEntryNew(&iOCT_registry_inst.globalEvents, eventDesc, &eventIndex);
    } else {
        registryEntry = (eOCT_eventDescription*)eOCT_pool_addEntryNew(&iOCT_registry_inst.localEvents, eventDesc, &eventIndex);
    }
    eventDesc->eventTypeIndex_reg = eventIndex;
    registryEntry->eventTypeIndex_reg = eventIndex;

    if (eventDesc->keyCacheLocation) {
        eOCT_eventKey key = {
            .name = eventDesc->name,
            .eventTypeIndex = eventDesc->eventTypeIndex_reg,
            .global = eventDesc->global,
            .globalEventPool = NULL		// set later
        };
        *eventDesc->keyCacheLocation = key;
    } else {
        OCT_ERROR_LOG(OCT_ERR_NOT_PROVIDED, "Key storage location not provided, component cannot be accessed without a key.");
    }
}