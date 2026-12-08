# SCons 构建配置：告知引擎本模块的编译条件与构建选项。
def can_build(env, platform):
    # 本模块只依赖引擎自带的 3D/骨骼/物理 API，无第三方依赖。
    # 关闭 3D 或 3D 物理的精简构建缺少 SkeletonModifier3D / PhysicsDirectSpaceState3D，无法编译。
    return not env["disable_3d"] and not env["disable_physics_3d"]


def configure(env):
    # 本模块无需额外的构建选项或链接配置。
    pass


def get_doc_classes():
    # 公开到引擎类参考的类名清单。
    return [
        "VRMConstraintSimulator",
        "VRMSpringBoneSimulation",
    ]


def get_doc_path():
    # 类参考 XML 所在目录，相对模块根目录。
    return "doc/classes"
