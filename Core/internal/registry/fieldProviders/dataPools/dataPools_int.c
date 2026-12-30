#include "registry/fieldProviders/dataPools_eng.h"

#include "registry/registry_int.h"

void iOCT_dataPool_register(eOCT_dataPoolDescription* dataPoolDesc) {
    OCT_index dataPoolIndex;
    eOCT_dataPoolDescription* registryEntry;

    if (dataPoolDesc->global) {
        registryEntry = (eOCT_dataPoolDescription*)eOCT_pool_addEntryNew(&iOCT_registry_inst.globalDataPools, dataPoolDesc, &dataPoolIndex);
    } else {
        registryEntry = (eOCT_dataPoolDescription*)eOCT_pool_addEntryNew(&iOCT_registry_inst.localDataPools, dataPoolDesc, &dataPoolIndex);
    }
    dataPoolDesc->dataPoolTypeIndex_reg = dataPoolIndex;
    registryEntry->dataPoolTypeIndex_reg = dataPoolIndex;

    if (dataPoolDesc->keyCacheLocation) {
        eOCT_dataPoolKey key = {
            .name = dataPoolDesc->name,
            .dataPoolTypeIndex = dataPoolDesc->dataPoolTypeIndex_reg,
            .global = dataPoolDesc->global,
            .globalMappedPool = NULL	// set later
        };
        *dataPoolDesc->keyCacheLocation = key;
    }
}