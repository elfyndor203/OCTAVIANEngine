
#include "OCT_Core_eng.h"

#include "inputSystem_int.h"
#include "inputs_int.h"

static void iOCT_input_printButton(OCT_BUTTON buttons);

void iOCT_input_keyPressCallback(void* fieldLoc) {
    eOCT_dataUnion eventUnion = *(eOCT_dataUnion*)fieldLoc;
    OCT_BUTTON button = eventUnion.button;
    iOCT_button_updateState(button, OCT_BUTTONSTATE_PRESSED);
}

void iOCT_input_keyReleaseCallback(void* fieldLoc) {
    eOCT_dataUnion eventUnion = *(eOCT_dataUnion*)fieldLoc;
    OCT_BUTTON button = eventUnion.button;
    iOCT_button_updateState(button, OCT_BUTTONSTATE_RELEASED);
}

void iOCT_input_mouseScrollCallback(void* fieldLoc) {
    eOCT_dataUnion eventUnion = *(eOCT_dataUnion*)fieldLoc;
    float yDelta = eventUnion.float32;

    iOCT_inputSystem_inst.mouseScrollDelta += yDelta;

    if (yDelta > 0.0f) {
        iOCT_button_updateState(OCT_MOUSE_SCROLL_DOWN, OCT_BUTTONSTATE_PRESSED);
    }
    if (yDelta < 0.0f) {
        iOCT_button_updateState(OCT_MOUSE_SCROLL_UP, OCT_BUTTONSTATE_PRESSED);
    }
}

static void iOCT_input_printButton(OCT_BUTTON buttons) {
    const char* string = OCT_BUTTONS_NAMES[buttons];

    printf("%s", string);
}