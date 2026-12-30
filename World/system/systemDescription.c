#include "OCT_Core_eng.h"
#include <stddef.h>
#include <stdio.h>

#include "world/world_int.h"
#include "transform2D/transform2D_int.h"

void system_register_WORLD() {
	eOCT_fieldDescription position = {
		.name = "PUBLIC_FIELD_position",
		.type = eOCT_TYPE_VEC2,
		.offset = offsetof(iOCT_transform2D, position),
		.providerType = eOCT_FIELDPROVIDER_COMPONENT
	};
	eOCT_fieldDescription rotation = {
		.name = "PUBLIC_FIELD_rotation",
		.type = eOCT_TYPE_FLOAT32,
		.offset = offsetof(iOCT_transform2D, rotation),
		.providerType = eOCT_FIELDPROVIDER_COMPONENT
	};
	eOCT_fieldDescription scaleX = {
		.name = "scale.x",
		.type = eOCT_TYPE_FLOAT32,
		.offset = offsetof(iOCT_transform2D, scale) + offsetof(OCT_vec2, x),
		.providerType = eOCT_FIELDPROVIDER_COMPONENT
	};
	eOCT_fieldDescription scaleY = {
		.name = "scale.y",
		.type = eOCT_TYPE_FLOAT32,
		.offset = offsetof(iOCT_transform2D, scale) + offsetof(OCT_vec2, y),
		.providerType = eOCT_FIELDPROVIDER_COMPONENT
	};
	eOCT_fieldDescription matrix2D = {
		.name = "PUBLIC_FIELD_globalTransform2D",
		.type = eOCT_TYPE_MAT3,
		.offset = offsetof(iOCT_transform2D, globalMatrix),
		.providerType = eOCT_FIELDPROVIDER_COMPONENT
	};
	eOCT_fieldDescription transformParent = {
		.name = "PUBLIC_FIELD_transformParent",
		.type = eOCT_TYPE_LOCAL,
		.providerType = eOCT_FIELDPROVIDER_COMPONENT,
		.offset = offsetof(iOCT_transform2D, parentEntityHandle)
	};

	eOCT_componentDescription transform2D = {
		.name = "transform2D",
		.stride = sizeof(iOCT_transform2D),
		.providedFields = eOCT_generateFieldDescriptionPool(6, position, rotation, scaleX, scaleY, matrix2D, transformParent, eOCT_END_FIELDS),
		.keyDestination = &iOCT_world_inst.transform2DKey,
		.rootAttachmentFx = iOCT_transform2D_generateRoot,
		.sortValueOffset = offsetof(iOCT_transform2D, depth),
		.entityHandleValueOffset = offsetof(iOCT_transform2D, entityHandle)
	};

	eOCT_fieldRequest deltaTime = {
		.name = "PUBLIC_FIELD_deltaFrameTime",
		.type = eOCT_TYPE_DOUBLE64,
		.ticketDestination = &iOCT_world_inst.deltaTimeTicket,
		.providerType = eOCT_FIELDPROVIDER_SINGLE,
		.optional = false
	};
	eOCT_systemDescription world = {
		.name = "WORLD",
		.providedComponents = eOCT_generateComponentDescriptionPool(1, transform2D, eOCT_END_COMPONENTS),
		.providedDataPools = eOCT_POOL_EMPTY,
		.requestedFields = eOCT_generateFieldRequestPool(1, deltaTime, eOCT_END_REQUESTS),
		.systemInitFx = iOCT_world_init
	};

	iOCT_world_inst.systemID = eOCT_system_register(world);
}