#ifndef VRM_REGISTER_TYPES_H
#define VRM_REGISTER_TYPES_H

#include "modules/register_module_types.h"

// 模块初始化入口：在 SCENE 阶段向 ClassDB 注册本模块的各类。
void initialize_vrm_module(ModuleInitializationLevel p_level);
// 模块卸载入口：注销本模块注册的类。
void uninitialize_vrm_module(ModuleInitializationLevel p_level);

#endif // VRM_REGISTER_TYPES_H
