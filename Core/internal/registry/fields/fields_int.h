#pragma once
#include "registry/fields/fields_eng.h"

eOCT_pool* iOCT_field_getSourcePool(OCT_global contextHandle, eOCT_fieldTicket fieldTicket);

void iOCT_field_register(eOCT_fieldDescription* field, OCT_index fieldNum, OCT_ID systemID, OCT_index providerIndex, bool global);
OCT_index iOCT_field_registerMulti(eOCT_pool providedFields, OCT_ID systemID, OCT_index providerIndex, bool global);