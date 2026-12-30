
#include "OCT_Core_eng.h"

#include "inputSystem_int.h"
#include "input/inputs_int.h"
#include "interact/interactBox2D_int.h"

void TEMP_OCT_keyEventCallback(void* dataLoc) {
    OCT_BUTTON* button = (OCT_BUTTON*)dataLoc;
    printf("Button pressed!!!!! Value: %d\n", *(int*)dataLoc);
}

void system_register_INPUT() {
    eOCT_fieldRequest buttonPress = eOCT_field_requestSubscribe("octButtonPress",eOCT_TYPE_BUTTON,
                                                                eOCT_FIELDPROVIDER_EVENT, true, false,
                                                                &iOCT_inputSystem_inst.buttonPressTicket,
                                                                iOCT_input_keyPressCallback);

    eOCT_fieldRequest buttonRelease = eOCT_field_requestSubscribe("octButtonRelease",eOCT_TYPE_BUTTON,
                                                                  eOCT_FIELDPROVIDER_EVENT, true, false,
                                                                  &iOCT_inputSystem_inst.buttonReleaseTicket,
                                                                  iOCT_input_keyReleaseCallback);

    eOCT_fieldRequest mouseScroll = eOCT_field_requestSubscribe("octMouseScrollDelta",eOCT_TYPE_FLOAT32,
                                                                eOCT_FIELDPROVIDER_EVENT, true, false,
                                                                &iOCT_inputSystem_inst.mouseScrollTicket,
                                                                iOCT_input_mouseScrollCallback);

    eOCT_fieldRequest deltaTime = eOCT_field_requestRead("PUBLIC_FIELD_deltaFrameTime", eOCT_TYPE_DOUBLE64,
                                                         eOCT_FIELDPROVIDER_SINGLE, true, false,
                                                         &iOCT_inputSystem_inst.deltaTimeTicket);
    eOCT_componentDescription interactBox = {
        .name = "interactBox",
        .keyDestination = &iOCT_inputSystem_inst.interactBoxKey,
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
        .providedSingles = eOCT_POOL_EMPTY,
        .requestedFields = eOCT_generateFieldRequestPool(4, buttonPress, buttonRelease, mouseScroll, deltaTime, eOCT_END_REQUESTS),
        .systemInitFx = system_init_INPUT
    };

    iOCT_inputSystem_inst.systemID = eOCT_system_register(inputSystem);
}
