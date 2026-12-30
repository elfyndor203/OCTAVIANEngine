#pragma once
#include "types_int.h"

#include "layout/types.h"
#include <inttypes.h>
#include "events/events_int.h"

struct iOCT_globals {
    uint64_t frameCount;
    uint64_t timeCountMs;

    eOCT_pool globalSingles;    // a pool of all global single fields
    eOCT_pool globalEvents;     // a pool of all global event fields
    eOCT_pool globalEventCallbacks;
    eOCT_pool globalDataPools;  // a pool of mapped pools
};

extern iOCT_globals iOCT_globals_inst;

void iOCT_globals_registerCallback(OCT_index eventTypeIndex, eOCT_subscriberCallback callback);