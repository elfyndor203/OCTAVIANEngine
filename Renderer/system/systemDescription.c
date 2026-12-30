#include "systemDescription_renderer.h"

#include "OCT_Core_eng.h"

#include "renderer/renderer_int.h"
#include "renderer/sprite2D/sprite2D_int.h"
#include "renderer/camera2D/camera2D_int.h"
#include "window/window/window_int.h"
#include "window/windowSystem_int.h"
#include "window/inputs/inputs_int.h"

void system_register_RENDERER() {
    eOCT_fieldDescription screenSpace = {
        .name = "screenSpace",
        .offset = 0,
        .providerType = eOCT_FIELDPROVIDER_SINGLE,
        .type = eOCT_TYPE_BOOL8
    };
    eOCT_singleDescription screenSpaceSingle = {
        .name = "screenSpace",
        .providedField = screenSpace,
        .global = false,
        .keyCacheLocation = &iOCT_renderer_inst.screenSpaceKey
    };
    // eOCT_fieldDescription screenSpaceZoom = {
    //     .name = "screenSpaceZoom",
    //     .offset = 0,
    //     .providerType = eOCT_DATAPATTERN_SINGLE,
    //     .type = eOCT_DATATYPE_VEC2
    // };
    // eOCT_singleDescription screenSpaceZoomSingle = {
    //     .name = "screenSpaceZoom",
    //     .providedField = screenSpaceZoom,
    //     .global = false,
    //     .keyCacheLocation = &iOCT_renderer_inst.screenSpaceZoomKey
    // };
    eOCT_componentDescription sprite2D = {
        .name = "sprite2D",
        .providedFields = eOCT_POOL_EMPTY,
        .rootAttachmentFx = iOCT_sprite2D_root,
        .stride = sizeof(iOCT_sprite2D),
        .keyDestination = &iOCT_renderer_inst.sprite2DKey,
        .sortValueOffset = offsetof(iOCT_sprite2D, sortKey),
        .entityHandleValueOffset = offsetof(iOCT_sprite2D, entityHandle)
    };
    eOCT_componentDescription camera2D = {
        .name = "camera2D",
        .providedFields = eOCT_POOL_EMPTY,
        .rootAttachmentFx = NULL,
        .keyDestination = &iOCT_renderer_inst.camera2DKey,
        .sortValueOffset = eOCT_POOL_SORT_NONE,
        .stride = sizeof(iOCT_camera2D),
        .entityHandleValueOffset = offsetof(iOCT_camera2D, entityHandle)
    };

    eOCT_fieldRequest transform2D = {
        .name = "PUBLIC_FIELD_globalTransform2D",
        .type = eOCT_TYPE_MAT3,
        .ticketDestination = &iOCT_renderer_inst.globalMatrix2DTicket,
        .optional = false,
        .providerType = eOCT_FIELDPROVIDER_COMPONENT
    };

    eOCT_systemDescription rendererSystem = {
        .name = "Renderer",
        .providedComponents = eOCT_generateComponentDescriptionPool(2, sprite2D, camera2D, eOCT_END_COMPONENTS),
        .providedDataPools = eOCT_POOL_EMPTY,
        .providedSingles = eOCT_generateSingleDescriptionPool(1, screenSpaceSingle, eOCT_END_SINGLES),
        .requestedFields = eOCT_generateFieldRequestPool(1, transform2D, eOCT_END_REQUESTS),
        .systemInitFx = system_init_RENDERER,
        .contextInitFx = iOCT_renderer_contextSetup
    };

    iOCT_renderer_inst.systemID = eOCT_system_register(rendererSystem);
}

void system_register_WINDOW() {
    eOCT_singleDescription cursorPos = {
        .name = "contextCursorPosSingle",
        .global = false,
        .keyCacheLocation = &iOCT_windowSystem_inst.cursorPosKey,
        .providedField = {
            .name = "contextCursorPos",
            .providerType = eOCT_FIELDPROVIDER_SINGLE,
            .offset = 0,
            .type = eOCT_TYPE_VEC2
        }
    };
    eOCT_eventDescription octButtonPress = {
        .name = "octButtonPress",
        .global = true,
        .keyCacheLocation = &iOCT_windowSystem_inst.octButtonPressEventKey,
        .providedField  = {
            .name = "octButtonPress",
            .type = eOCT_TYPE_BUTTON,
            .offset = 0,
            .providerType = eOCT_FIELDPROVIDER_EVENT
        }
    };
    eOCT_eventDescription octButtonRelease = {
        .name = "octButtonRelease",
        .global = true,
        .keyCacheLocation = &iOCT_windowSystem_inst.octButtonReleaseEventKey,
        .providedField  = {
            .name = "octButtonRelease",
            .type = eOCT_TYPE_BUTTON,
            .offset = 0,
            .providerType = eOCT_FIELDPROVIDER_EVENT
        }
    };
    eOCT_eventDescription mouseScrollDelta = {
        .name = "octMouseScrollEvent",
        .global = true,
        .keyCacheLocation = &iOCT_windowSystem_inst.mouseScrollEventKey,
        .providedField = {
            .name = "octMouseScrollDelta",
            .providerType = eOCT_FIELDPROVIDER_EVENT,
            .offset = 0,
            .type = eOCT_TYPE_FLOAT32
        }
    };

    eOCT_fieldRequest transform2D = {
        .name = "PUBLIC_FIELD_globalTransform2D",
        .optional = false,
        .ticketDestination = &iOCT_windowSystem_inst.transform2DTicket,
        .type = eOCT_TYPE_MAT3,
        .providerType = eOCT_FIELDPROVIDER_COMPONENT
    };

    eOCT_systemDescription windowSystem = {
        .name = "Window",
        .providedDataPools = eOCT_POOL_EMPTY,
        .providedComponents = eOCT_POOL_EMPTY,
        .providedEvents = eOCT_generateEventDescriptionPool(3, octButtonPress, octButtonRelease, mouseScrollDelta, eOCT_END_EVENTS),
        .providedSingles = eOCT_generateSingleDescriptionPool(1, cursorPos, eOCT_END_SINGLES),
        .requestedFields = eOCT_generateFieldRequestPool(1, transform2D, eOCT_END_REQUESTS),
        .systemInitFx = system_init_WINDOW
    };

    iOCT_windowSystem_inst.systemID = eOCT_system_register(windowSystem);
}