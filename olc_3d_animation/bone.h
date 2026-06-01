#pragma once
#ifndef BONE_STRUCT_H
#define BONE_STRUCT_H
#include "mat4.h"
struct Bone {
	int parent = -1;
	cmn::Mat4 mat_local;
	cmn::Mat4 mat_inv_model;
};
#endif
