
#include "OCT_Core_eng.h"

#include "inputSystem_int.h"
#include "interact/interactBox2D_int.h"

void TEMP_OCT_keyEventCallback(void* dataLoc) {
    OCT_BUTTON* button = (OCT_BUTTON*)dataLoc;
    printf("Button pressed!!!!! Value: %d\n", *(int*)dataLoc);
}

void system_register_INPUT() {
    eOCT_fieldRequest key = {
        .name = "glfwKeys",
        .type = eOCT_TYPE_INT64,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.keyTicket,
        .providerType = eOCT_FIELDPROVIDER_EVENT
    };
    eOCT_fieldRequest keyPress = {
        .name = "glfwKeyPress",
        .type = eOCT_TYPE_BOOL8,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.keyPressTicket,
        .providerType = eOCT_FIELDPROVIDER_EVENT
    };
    eOCT_fieldRequest keyRelease = {
        .name = "glfwKeyRelease",
        .type = eOCT_TYPE_BOOL8,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.keyReleaseTicket,
        .providerType = eOCT_FIELDPROVIDER_EVENT,
    };
    eOCT_fieldRequest mouseButton = {
        .name = "glfwMouseButton",
        .type = eOCT_TYPE_INT64,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.mouseButtonTicket,
        .providerType = eOCT_FIELDPROVIDER_EVENT,
        .groupName_opt = "mouseButtons"
    };
    eOCT_fieldRequest mouseButtonPress = {
        .name = "glfwMouseButtonPress",
        .type = eOCT_TYPE_BOOL8,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.mouseButtonPressTicket,
        .providerType = eOCT_FIELDPROVIDER_EVENT,
        .groupName_opt = "mouseButtons"
    };
    eOCT_fieldRequest mouseButtonRelease = {
        .name = "glfwMouseButtonRelease",
        .type = eOCT_TYPE_BOOL8,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.mouseButtonReleaseTicket,
        .providerType = eOCT_FIELDPROVIDER_EVENT,
        .groupName_opt = "mouseButtons"
    };

    eOCT_fieldDescription TEMP_OCT_JKEYUPDATEFIELD = {
        .name = "TEMP_OCT_JUPDATEFIELD",
        .type = eOCT_TYPE_INT64,    // need to change to AorB
        .offset = 0,
        .providerType = eOCT_FIELDPROVIDER_SINGLE,
        .providerOnWriteCallback_opt = TEMP_OCT_keyEventCallback
    };

    eOCT_singleDescription TEMP_OCT_JUPDATESINGLE = {
        .name = "TEMP_OCT_JUPDATESINGLE",
        .global = true,
        .keyCacheLocation = &iOCT_inputSystem_inst.TEMP_OCT_JUPDATESINGLEKEY,
        .providedField = TEMP_OCT_JKEYUPDATEFIELD
    };

    eOCT_singleDescription octKeyPress = {
        .name = "octKeyPress",
        .global = true,
        .providedField  = {
            .name = "octKeyPress",
            .type = eOCT_TYPE_BUTTON,
            .offset = 0,
            .providerType = eOCT_FIELDPROVIDER_SINGLE,
            .providerOnWriteCallback_opt = TEMP_OCT_keyEventCallback
        },
        .keyCacheLocation = &iOCT_inputSystem_inst.keyPressSingleKey,
    };
    eOCT_singleDescription octKeyRelease = {
        .name = "octKeyRelease",
        .global = true,
        .providedField  = {
            .name = "octKeyRelease",
            .type = eOCT_TYPE_BUTTON,
            .offset = 0,
            .providerType = eOCT_FIELDPROVIDER_SINGLE,
            .providerOnWriteCallback_opt = TEMP_OCT_keyEventCallback
        },
        .keyCacheLocation = &iOCT_inputSystem_inst.keyReleaseSingleKey
    };
    // eOCT_eventDescription TEMP_OCT_JUPDATEEVENT = {
    //     .name = "TEMP_OCT_JUPDATEEVENT",
    //     .keyCacheLocation = &iOCT_inputSystem_inst.TEMP_OCT_JUPDATEEVENTKEY,
    //     .global = true,
    //     .providedFields = eOCT_generateFieldDescriptionPool(1, TEMP_OCT_JKEYUPDATEFIELD, eOCT_END_FIELDS),
    //     .updateCallback = TEMP_OCT_keyEventCallback
    // };
    // eOCT_fieldRequest mouseMoveX = {
    //     .name = "glfwMouseXPos",
    //     .type = eOCT_DATATYPE_FLOAT32,
    //     .optional = false,
    //     .ticketCache = &iOCT_inputSystem_inst.mousePositionXTicket,
    //     .providerType = eOCT_DATAPATTERN_EVENT
    // };
    // eOCT_fieldRequest mouseMoveY = {
    //     .name = "glfwMouseYPos",
    //     .type = eOCT_DATATYPE_FLOAT32,
    //     .optional = false,
    //     .ticketCache = &iOCT_inputSystem_inst.mousePositionYTicket,
    //     .providerType = eOCT_DATAPATTERN_EVENT
    // };
    eOCT_fieldRequest mouseScroll = {
        .name = "glfwMouseScrollDelta",
        .type = eOCT_TYPE_FLOAT32,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.mouseScrollTicket,
        .providerType = eOCT_FIELDPROVIDER_EVENT
    };
    // eOCT_fieldRequest activeCamera = {
    //     .name = "screenToWorldMatrix",
    //     .type = eOCT_DATATYPE_MAT3,
    //     .optional = false,
    //     .ticketCache = &iOCT_inputSystem_inst.cameraMatrixTicket
    // };
    eOCT_fieldRequest deltaTime = {
        .name = "deltaFrameTime",
        .type = eOCT_TYPE_DOUBLE64,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.deltaTimeTicket,
        .providerType = eOCT_FIELDPROVIDER_SINGLE
    };

    eOCT_componentDescription interactBox = {
        .name = "interactBox",
        .keyCacheLocation = &iOCT_inputSystem_inst.interactBoxKey,
        .providedFields = eOCT_POOL_EMPTY,
        .entityHandleValueOffset = offsetof(iOCT_interactBox2D, entity),
        .sort = true,
        .sortValueOffset = offsetof(iOCT_interactBox2D, layer),
        .stride = sizeof(iOCT_interactBox2D)
    };

    eOCT_systemDescription inputSystem = {
        .name = "INPUT",
        .providedComponents = eOCT_generateComponentDescriptionPool(1, interactBox, eOCT_END_COMPONENTS),
        .providedDataPools = eOCT_POOL_EMPTY,
        .providedEvents = eOCT_POOL_EMPTY,
        .providedSingles = eOCT_generateSingleDescriptionPool(3, TEMP_OCT_JUPDATESINGLE, octKeyPress, octKeyRelease, eOCT_END_SINGLES),
        .requestedFields = eOCT_generateFieldRequestPool(8, key, keyPress, keyRelease, mouseButton, mouseButtonPress, mouseButtonRelease, mouseScroll, deltaTime, eOCT_END_REQUESTS),
        .systemInitFx = system_init_INPUT
    };

    iOCT_inputSystem_inst.systemID = eOCT_registry_registerSystem(inputSystem);
}
