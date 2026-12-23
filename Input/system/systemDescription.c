
#include "OCT_Core_eng.h"

#include "inputSystem_int.h"
#include "interact/interactBox2D_int.h"

void TEMP_OCT_keyPressCallback(void* dataLoc) {
    OCT_BUTTON* button = (OCT_BUTTON*)dataLoc;
    printf("Button pressed!!!!! Value: %d\n", *(int*)dataLoc);
}
void TEMP_OCT_keyReleaseCallback(void* dataLoc) {
    OCT_BUTTON* button = (OCT_BUTTON*)dataLoc;
    printf("Button released!!!!! Value: %d\n", *(int*)dataLoc);
}

void system_register_INPUT() {
#pragma region glfw
    eOCT_fieldRequest key = {
        .name = "glfwKeys",
        .type = eOCT_TYPE_INT64,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.keyTicket,
        .providerType = eOCT_DATAPATTERN_EVENT
    };
    eOCT_fieldRequest keyPress = {
        .name = "glfwKeyPress",
        .type = eOCT_TYPE_BOOL8,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.keyPressTicket,
        .providerType = eOCT_DATAPATTERN_EVENT
    };
    eOCT_fieldRequest keyRelease = {
        .name = "glfwKeyRelease",
        .type = eOCT_TYPE_BOOL8,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.keyReleaseTicket,
        .providerType = eOCT_DATAPATTERN_EVENT,
    };
    eOCT_fieldRequest mouseButton = {
        .name = "glfwMouseButton",
        .type = eOCT_TYPE_INT64,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.mouseButtonTicket,
        .providerType = eOCT_DATAPATTERN_EVENT,
        .groupName_opt = "mouseButtons"
    };
    eOCT_fieldRequest mouseButtonPress = {
        .name = "glfwMouseButtonPress",
        .type = eOCT_TYPE_BOOL8,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.mouseButtonPressTicket,
        .providerType = eOCT_DATAPATTERN_EVENT,
        .groupName_opt = "mouseButtons"
    };
    eOCT_fieldRequest mouseButtonRelease = {
        .name = "glfwMouseButtonRelease",
        .type = eOCT_TYPE_BOOL8,
        .optional = false,
        .ticketCache = &iOCT_inputSystem_inst.mouseButtonReleaseTicket,
        .providerType = eOCT_DATAPATTERN_EVENT,
        .groupName_opt = "mouseButtons"
    };
#pragma endregion

#pragma region keys
    // W
    eOCT_fieldDescription keyPress_W_field = {
        .name = "eOCT_FIELD_KEYPRESS_W",
        .type = eOCT_TYPE_BOOL8,
        .offset = 0,
        .providerType = eOCT_DATAPATTERN_SINGLE,
        .onWrite_opt = TEMP_OCT_keyPressCallback
    };
    eOCT_singleDescription keyPress_W_single = {
        .name = "eOCT_SINGLE_KEYPRESS_W",
        .global = true,
        .providedField = keyPress_W_field,
        .keyCacheLocation = &iOCT_inputSystem_inst.keyPress_W_key,
    };
    eOCT_fieldDescription keyRelease_W_field = {
        .name = "eOCT_FIELD_KEYRELEASE_W",
        .type = eOCT_TYPE_BOOL8,
        .offset = 0,
        .providerType = eOCT_DATAPATTERN_SINGLE,
        .onWrite_opt = TEMP_OCT_keyReleaseCallback
    };
    eOCT_singleDescription keyRelease_W_single = {
        .name = "eOCT_SINGLE_KEYRELEASE_W",
        .global = true,
        .providedField = keyRelease_W_field,
        .keyCacheLocation = &iOCT_inputSystem_inst.keyRelease_W_key,
    };
        // A
    eOCT_fieldDescription keyPress_A_field = {
        .name = "eOCT_FIELD_KEYPRESS_A",
        .type = eOCT_TYPE_BOOL8,
        .offset = 0,
        .providerType = eOCT_DATAPATTERN_SINGLE,
        .onWrite_opt = TEMP_OCT_keyPressCallback
    };
    eOCT_singleDescription keyPress_A_single = {
        .name = "eOCT_SINGLE_KEYPRESS_A",
        .global = true,
        .providedField = keyPress_A_field,
        .keyCacheLocation = &iOCT_inputSystem_inst.keyPress_A_key,
    };
    eOCT_fieldDescription keyRelease_A_field = {
        .name = "eOCT_FIELD_KEYRELEASE_A",
        .type = eOCT_TYPE_BOOL8,
        .offset = 0,
        .providerType = eOCT_DATAPATTERN_SINGLE,
        .onWrite_opt = TEMP_OCT_keyReleaseCallback
    };
    eOCT_singleDescription keyRelease_A_single = {
        .name = "eOCT_SINGLE_KEYRELEASE_A",
        .global = true,
        .providedField = keyRelease_A_field,
        .keyCacheLocation = &iOCT_inputSystem_inst.keyRelease_A_key,
    };
    // S
    eOCT_fieldDescription keyPress_S_field = {
        .name = "eOCT_FIELD_KEYPRESS_S",
        .type = eOCT_TYPE_BOOL8,
        .offset = 0,
        .providerType = eOCT_DATAPATTERN_SINGLE,
        .onWrite_opt = TEMP_OCT_keyPressCallback
    };
    eOCT_singleDescription keyPress_S_single = {
        .name = "eOCT_SINGLE_KEYPRESS_S",
        .global = true,
        .providedField = keyPress_S_field,
        .keyCacheLocation = &iOCT_inputSystem_inst.keyPress_S_key,
    };
    eOCT_fieldDescription keyRelease_S_field = {
        .name = "eOCT_FIELD_KEYRELEASE_S",
        .type = eOCT_TYPE_BOOL8,
        .offset = 0,
        .providerType = eOCT_DATAPATTERN_SINGLE,
        .onWrite_opt = TEMP_OCT_keyReleaseCallback
    };
    eOCT_singleDescription keyRelease_S_single = {
        .name = "eOCT_SINGLE_KEYRELEASE_S",
        .global = true,
        .providedField = keyRelease_S_field,
        .keyCacheLocation = &iOCT_inputSystem_inst.keyRelease_S_key,
    };

    // D
    eOCT_fieldDescription keyPress_D_field = {
        .name = "eOCT_FIELD_KEYPRESS_D",
        .type = eOCT_TYPE_BOOL8,
        .offset = 0,
        .providerType = eOCT_DATAPATTERN_SINGLE,
        .onWrite_opt = TEMP_OCT_keyPressCallback
    };
    eOCT_singleDescription keyPress_D_single = {
        .name = "eOCT_SINGLE_KEYPRESS_D",
        .global = true,
        .providedField = keyPress_D_field,
        .keyCacheLocation = &iOCT_inputSystem_inst.keyPress_D_key,
    };
    eOCT_fieldDescription keyRelease_D_field = {
        .name = "eOCT_FIELD_KEYRELEASE_D",
        .type = eOCT_TYPE_BOOL8,
        .offset = 0,
        .providerType = eOCT_DATAPATTERN_SINGLE,
        .onWrite_opt = TEMP_OCT_keyReleaseCallback
    };
    eOCT_singleDescription keyRelease_D_single = {
        .name = "eOCT_SINGLE_KEYRELEASE_D",
        .global = true,
        .providedField = keyRelease_D_field,
        .keyCacheLocation = &iOCT_inputSystem_inst.keyRelease_D_key,
    };

    // Space
    eOCT_fieldDescription keyPress_SPACE_field = {
        .name = "eOCT_FIELD_KEYPRESS_SPACE",
        .type = eOCT_TYPE_BOOL8,
        .offset = 0,
        .providerType = eOCT_DATAPATTERN_SINGLE,
        .onWrite_opt = TEMP_OCT_keyPressCallback
    };
    eOCT_singleDescription keyPress_SPACE_single = {
        .name = "eOCT_SINGLE_KEYPRESS_SPACE",
        .global = true,
        .providedField = keyPress_SPACE_field,
        .keyCacheLocation = &iOCT_inputSystem_inst.keyPress_SPACE_key,
    };
    eOCT_fieldDescription keyRelease_SPACE_field = {
        .name = "eOCT_FIELD_KEYRELEASE_SPACE",
        .type = eOCT_TYPE_BOOL8,
        .offset = 0,
        .providerType = eOCT_DATAPATTERN_SINGLE,
        .onWrite_opt = TEMP_OCT_keyReleaseCallback
    };
    eOCT_singleDescription keyRelease_SPACE_single = {
        .name = "eOCT_SINGLE_KEYRELEASE_SPACE",
        .global = true,
        .providedField = keyRelease_SPACE_field,
        .keyCacheLocation = &iOCT_inputSystem_inst.keyRelease_SPACE_key,
    };

    #pragma endregion


    // eOCT_fieldDescription TEMP_OCT_JKEYUPDATEFIELD = {
    //     .name = "TEMP_OCT_JUPDATEFIELD",
    //     .type = eOCT_TYPE_INT64,    // need to change to AorB
    //     .offset = 0,
    //     .providerType = eOCT_DATAPATTERN_SINGLE,
    //     .onWrite_opt = TEMP_OCT_keyEventCallback
    // };
    //
    // eOCT_singleDescription TEMP_OCT_JUPDATESINGLE = {
    //     .name = "TEMP_OCT_JUPDATESINGLE",
    //     .global = true,
    //     .keyCacheLocation = &iOCT_inputSystem_inst.TEMP_OCT_JUPDATESINGLEKEY,
    //     .providedField = TEMP_OCT_JKEYUPDATEFIELD
    // };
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
        .providerType = eOCT_DATAPATTERN_EVENT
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
        .providerType = eOCT_DATAPATTERN_SINGLE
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
        .providedSingles = eOCT_generateSingleDescriptionPool(10, keyPress_W_single, keyRelease_W_single,
                                                              keyPress_A_single, keyRelease_A_single,
                                                              keyPress_S_single, keyRelease_S_single,
                                                              keyPress_D_single,keyRelease_D_single,
                                                              keyPress_SPACE_single, keyRelease_SPACE_single, eOCT_END_SINGLES),
        .requestedFields = eOCT_generateFieldRequestPool(8, key, keyPress, keyRelease, mouseButton, mouseButtonPress, mouseButtonRelease, mouseScroll, deltaTime, eOCT_END_REQUESTS),
        .systemInitFx = system_init_INPUT
    };

    iOCT_inputSystem_inst.systemID = eOCT_registry_registerSystem(inputSystem);
}
