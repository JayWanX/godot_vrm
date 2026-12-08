#include "register_types.h"

#include "constraints/vrm_constraint_simulator.h"
#include "spring_bone/godot/vrm_spring_bone_simulation.h"

#include "core/object/class_db.h"

// 模块初始化入口，由引擎构建系统按初始化层级回调。
// 本模块只依赖 3D 骨骼与物理查询 API，在 SCENE 阶段注册即可。
void initialize_vrm_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}

	// 向 ClassDB 注册类，使 GDScript 中可使用 VRM 骨骼约束与 SpringBone 模拟。
	GDREGISTER_CLASS(VRMConstraintSimulator);
	GDREGISTER_CLASS(VRMSpringBoneSimulation);
}

void uninitialize_vrm_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}
