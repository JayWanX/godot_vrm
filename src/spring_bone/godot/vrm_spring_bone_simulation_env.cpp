#include "spring_bone_constants.h"
#include "vrm_spring_bone_simulation.h"

#include "scene/resources/3d/capsule_shape_3d.h"
#include "scene/3d/physics/collision_object_3d.h"
#include "servers/physics_3d/physics_server_3d.h"
#include "scene/3d/skeleton_3d.h"
#include "scene/resources/3d/world_3d.h"
#include "core/math/math_funcs.h"
#include "core/templates/hash_set.h"


// ---------------------------------------------------------------------------
// Environment collision property accessors
// ---------------------------------------------------------------------------

void VRMSpringBoneSimulation::set_environment_collision_enabled(
    bool p_enabled) {
  environment_collision_enabled = p_enabled;
}
bool VRMSpringBoneSimulation::is_environment_collision_enabled() const {
  return environment_collision_enabled;
}
void VRMSpringBoneSimulation::set_environment_collision_mask(uint32_t p_mask) {
  environment_collision_mask = p_mask;
}
uint32_t VRMSpringBoneSimulation::get_environment_collision_mask() const {
  return environment_collision_mask;
}
void VRMSpringBoneSimulation::set_environment_collision_bounce_damping(
    float p_damping) {
  environment_collision_bounce_damping = p_damping;
}
float VRMSpringBoneSimulation::get_environment_collision_bounce_damping()
    const {
  return environment_collision_bounce_damping;
}

// ---------------------------------------------------------------------------
// PhysicsServer3D query — capsule shape covering the full bone segment.
// Returns a world-space push vector that moves the tail out of the collider.
// ---------------------------------------------------------------------------

void VRMSpringBoneSimulation::_query_game_object_collisions(
    Skeleton3D *skel, const Vector3 &origin_world, const Vector3 &tail_world,
    float radius, uint32_t mask, Vector3 &out_push, float &out_t) {
  out_push = Vector3();
  out_t = 1.0f;
  if (!skel)
    return;

  Ref<World3D> world = skel->get_world_3d();
  if (world.is_null())
    return;

  PhysicsDirectSpaceState3D *space_state = world->get_direct_space_state();
  if (!space_state)
    return;

  // Capsule covers the full bone segment (origin → tail)
  Vector3 bone_dir = tail_world - origin_world;
  float bone_length = bone_dir.length();
  if (bone_length < 0.0001f)
    return;

  // SCALE FIX: Scale radius by skeleton's global scale
  float skel_scale = skel->get_global_transform().basis.get_scale().y;
  float scaled_radius = radius * skel_scale;

  Vector3 mid_point = (origin_world + tail_world) * 0.5f;
  Vector3 axis = bone_dir / bone_length;

  // Align Y-up (capsule axis) with bone direction
  Basis rot_basis;
  if (Math::abs(axis.dot(Vector3(0, 1, 0))) > 0.9999f) {
    rot_basis = (axis.dot(Vector3(0, 1, 0)) > 0.0f)
                    ? Basis()
                    : Basis(Vector3(1, 0, 0), Math::PI);
  } else {
    Vector3 rot_axis = Vector3(0, 1, 0).cross(axis).normalized();
    float rot_angle = Math::acos(Vector3(0, 1, 0).dot(axis));
    rot_basis = Basis(rot_axis, rot_angle);
  }

  // 缓存胶囊形状资源：形状 RID 复用，避免每帧重建。
  if (env_query_shape.is_null()) {
    env_query_shape.instantiate();
  }

  env_query_shape->set_radius(scaled_radius);
  // GODOT 4 FIX: height is total height including radius.
  // For a swept sphere of length L, height must be L + 2R.
  env_query_shape->set_height(bone_length + scaled_radius * 2.0f);

  // 原生物理查询：直接构造 ShapeParameters，无需再经 GDScript 侧的查询参数对象。
  PhysicsDirectSpaceState3D::ShapeParameters params;
  params.shape_rid = env_query_shape->get_rid();
  params.transform = Transform3D(rot_basis, mid_point);
  params.collision_mask = mask;

  // Exclude the model's own collision objects
  Node *parent = skel->get_parent();
  if (parent) {
    CollisionObject3D *co = Object::cast_to<CollisionObject3D>(parent);
    if (co) {
      params.exclude.insert(co->get_rid());
    }
  }

  // 结果按"接触点对"写入定长缓冲：results[2i]=本方形状上的点，results[2i+1]=对方表面上的点。
  Vector3 results[64];
  int contact_count = 0;
  bool collided =
      space_state->collide_shape(params, results, 32, contact_count);
  if (!collided || contact_count < 1)
    return;

  // Deepest penetration → push out to surface
  float max_depth = 0.0f;
  Vector3 deepest_push;
  float bone_length_sq = bone_dir.length_squared();

  for (int i = 0; i < contact_count; i++) {
    // results[2i]=our shape, results[2i+1]=collided surface
    const Vector3 &contact_on_shape = results[i * 2];
    const Vector3 &contact_on_surface = results[i * 2 + 1];
    Vector3 push = contact_on_surface - contact_on_shape;
    float depth = push.length();
    if (depth > max_depth) {
      max_depth = depth;
      deepest_push = push;

      // Calculate t: projection of contact point on shape onto the bone axis
      if (bone_length_sq > 1e-8f) {
        float t =
            (contact_on_shape - origin_world).dot(bone_dir) / bone_length_sq;
        out_t = CLAMP(t, 0.0f, 1.0f);
      } else {
        out_t = 1.0f;
      }
    }
  }

  if (max_depth > 0.001f) {
    Vector3 normal = deepest_push.normalized();
    float margin = scaled_radius * SpringBoneConstants::ENV_SHAPE_MARGIN_FACTOR;
    out_push = normal * (max_depth + margin);
  }
}
