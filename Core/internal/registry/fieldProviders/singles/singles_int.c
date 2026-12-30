#include "registry/fieldProviders/singles_eng.h"

#include "OCT_Core_eng.h"

#include "registry/registry_int.h"

void iOCT_single_register(eOCT_singleDescription* singleDesc) {
    // assert(singleDesc->global && "Context local singles not yet implemented");
    OCT_index singleIndex;
    eOCT_singleDescription* registryEntry;

    if (singleDesc->global) {
        registryEntry = (eOCT_singleDescription*)eOCT_pool_addEntryNew(&iOCT_registry_inst.globalSingles, singleDesc, &singleIndex);
    } else {
        registryEntry = (eOCT_singleDescription*)eOCT_pool_addEntryNew(&iOCT_registry_inst.localSingles, singleDesc, &singleIndex);
    }
    singleDesc->singleTypeIndex_reg = singleIndex;
    registryEntry->singleTypeIndex_reg = singleIndex;

    if (singleDesc->keyCacheLocation) {
        eOCT_singleKey key = {
            .name = singleDesc->name,
            .singleTypeIndex = singleDesc->singleTypeIndex_reg,
            .global = singleDesc->global,
            .globalPool = NULL
        };
        *singleDesc->keyCacheLocation = key;
    } else {
        OCT_ERROR_LOG(OCT_ERR_NOT_PROVIDED, "Key storage location not provided, single cannot be accessed without a key.");
    }
}