#ifndef SPRING_BONE_GIZMO_H
#define SPRING_BONE_GIZMO_H

#include "spring_bone_types.h"

#include "scene/resources/immediate_mesh.h"
#include "core/math/color.h"
#include "core/math/transform_3d.h"

#include <vector>

class Skeleton3D;

namespace SpringBoneGizmo {

struct GizmoDrawParams {
  Color default_color;
  bool draw_spring_bones = true;
  bool draw_colliders = true;
  int display_mode = 0;
  bool simulate_in_local_space = false;
  float hit_radius_multiplier = 1.0f;
  float body_collider_radius_multiplier = 1.0f;
};

// Draw joint chain lines and collider wireframe spheres.
void draw_gizmo(ImmediateMesh *mesh, Skeleton3D *skel,
                const Transform3D &skel_to_gizmo,
                const std::vector<SpringBoneTypes::Chain> &chains,
                const std::vector<SpringBoneTypes::Collider> &colliders,
                const std::vector<SpringBoneTypes::CollisionImpact> &impacts,
                const GizmoDrawParams &params);

} // namespace SpringBoneGizmo


#endif // SPRING_BONE_GIZMO_H
