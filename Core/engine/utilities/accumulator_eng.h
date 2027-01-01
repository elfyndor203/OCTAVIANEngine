#pragma once

#include "layout/types.h"

typedef struct eOCT_accumulator {
    double simulationTimeStep;              // sent to system
    double accumulated;     // time passed since last update
    double threshold;       // 1.0 / hz
} eOCT_accumulator;