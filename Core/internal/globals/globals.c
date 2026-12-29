#include "globals_int.h"

#include <assert.h>

#include "events/events_int.h"
#include "layout/systems.h"
#include "registry/registry_int.h"
#include "../../engine/registry/fieldProviders/dataPools_eng.h"

iOCT_globals iOCT_globals_inst = { 0 };

void init_OCT_globals_init() {
    iOCT_globals_inst.globalSingles = eOCT_pool_open(OCT_ID_GLOBALS, eOCT_POOL_CAPACITY_DEFAULT, sizeof(eOCT_dataUnion));
    iOCT_globals_inst.globalEvents = eOCT_pool_open(OCT_ID_GLOBALS, eOCT_POOL_CAPACITY_DEFAULT, sizeof(eOCT_dataUnion));
    iOCT_globals_inst.globalDataPools = eOCT_pool_open(OCT_ID_GLOBALS, eOCT_POOL_CAPACITY_DEFAULT, sizeof(eOCT_mappedPool));
}

void init_OCT_globals_build(OCT_index globalSingles, OCT_index globalEvents, OCT_index globalDataPools) {
    for (OCT_index singleCtr = 0; singleCtr < globalSingles; singleCtr++) {
        eOCT_pool_addEntryNew(&iOCT_globals_inst.globalSingles, NULL, NULL);
    }
    for (OCT_index eventCtr = 0; eventCtr < globalEvents; eventCtr++) {
        eOCT_pool_addEntryNew(&iOCT_globals_inst.globalEvents, NULL, NULL);
    }

    for (OCT_index dataPoolCtr = 0; dataPoolCtr < globalDataPools; dataPoolCtr++) {
        eOCT_dataPoolDescription* dataPool = (eOCT_dataPoolDescription*)eOCT_pool_access(&iOCT_registry_inst.globalDataPools, dataPoolCtr, 0);

        eOCT_mappedPool newMPool = eOCT_mappedPool_open(OCT_ID_GLOBALS, eOCT_POOL_CAPACITY_DEFAULT, dataPool->stride, dataPool->elementIDValueOffset);
        eOCT_pool_addEntryNew(&iOCT_globals_inst.globalDataPools, &newMPool, NULL);
    }
}

void eOCT_globals_update() {
    // iOCT_eventManager_clear(&iOCT_globals_inst.globalEvents);
}