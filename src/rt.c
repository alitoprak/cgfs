#include "rt.h"

#include <float.h>

static float _clamp_float(float value, float min_value, float max_value) {
    if (value < min_value) {
        return min_value;
    }
    if (value > max_value) {
        return max_value;
    }
    return value;
}

static bool _ray_intersect_sphere(CGFS_Ray* ray, CGFS_Sphere* sphere, float* t1, float* t2) {
    CGFS_Vec3 oc = vec3_sub(ray->start, sphere->center);
    float a = vec3_dot(ray->direction, ray->direction);
    float b = 2.0f * vec3_dot(ray->direction, oc);
    float c = vec3_dot(oc, oc) - sphere->radius * sphere->radius;
    float discriminant = b * b - 4.0f * a * c;
    if (discriminant < 0.0f) {
        return false;
    }

    float sqrt_disc = sqrtf(discriminant);
    *t1 = (-b + sqrt_disc) / (2.0f * a);
    *t2 = (-b - sqrt_disc) / (2.0f * a);
    if (*t1 <= 0.0f && *t2 <= 0.0f) {
        return false;
    }

    return true;
}

static float _calculate_diffuse_reflection(CGFS_Vec3 to_light, CGFS_Vec3 normal, float intensity) {
    float numerator = fmaxf(0.0f, vec3_dot(to_light, normal));
    float denominator = vec3_len(to_light) * vec3_len(normal);
    return denominator > 0.0f ? intensity * numerator / denominator : 0.0f;
}

static float _calculate_specular_reflection(CGFS_Vec3 to_light, CGFS_Vec3 normal, CGFS_Vec3 view_dir, float intensity, float shininess) {
    if (shininess < 0.0f) {
        return 0.0f;
    }

    float n_dot_l = vec3_dot(to_light, normal);
    if (n_dot_l < 0.0f) {
        return 0.0f;
    }

    CGFS_Vec3 reflected_light = vec3_sub(vec3_mul(normal, 2.0f * n_dot_l), to_light);
    float numerator = fmaxf(0.0f, vec3_dot(reflected_light, view_dir));
    float denominator = vec3_len(reflected_light) * vec3_len(view_dir);
    return denominator > 0.0f ? intensity * powf(numerator / denominator, shininess) : 0.0f;
}

static CGFS_Color _calculate_ray_sphere_lighting(
    CGFS_Vec3 hit_pos,
    CGFS_Vec3 normal,
    CGFS_Vec3 view_dir,
    CGFS_AmbientLight* ambient_light,
    CGFS_PointLight* point_lights,
    size_t point_light_count,
    CGFS_DirectionalLight* directional_light,
    CGFS_Color sphere_color,
    int shininess
) {
    float final_intensity = ambient_light->intensity;

    for (size_t i = 0; i < point_light_count; i++) {
        CGFS_PointLight point_light = point_lights[i];
        CGFS_Vec3 to_point_light = vec3_sub(point_light.position, hit_pos);
        final_intensity += _calculate_diffuse_reflection(to_point_light, normal, point_light.intensity);
        final_intensity += _calculate_specular_reflection(to_point_light, normal, view_dir, point_light.intensity, (float)shininess);
    }

    final_intensity += _calculate_diffuse_reflection(directional_light->direction, normal, directional_light->intensity);
    final_intensity += _calculate_specular_reflection(directional_light->direction, normal, view_dir, directional_light->intensity, (float)shininess);

    CGFS_Color final_color = (CGFS_Color){
        .r = (unsigned char)_clamp_float(sphere_color.r * final_intensity, 0.0f, 255.0f),
        .g = (unsigned char)_clamp_float(sphere_color.g * final_intensity, 0.0f, 255.0f),
        .b = (unsigned char)_clamp_float(sphere_color.b * final_intensity, 0.0f, 255.0f),
        .a = 255,
    };
    return final_color;
}

CGFS_Color ray_trace_sphere(
    CGFS_Ray* ray,
    CGFS_AmbientLight* ambient_light,
    CGFS_PointLight* point_lights,
    size_t point_light_count,
    CGFS_DirectionalLight* directional_light,
    CGFS_Sphere* spheres,
    size_t sphere_count
) {
    float closest_t = INFINITY;
    CGFS_Sphere closest_sphere;

    for (size_t i = 0; i < sphere_count; i++) {
        CGFS_Sphere sphere = spheres[i];

        float t1, t2;
        if (!_ray_intersect_sphere(ray, &sphere, &t1, &t2)) {
            continue;
        }

        float hit_t = INFINITY;
        if (t1 > 0.0f && t1 < hit_t) {
            hit_t = t1;
        }
        if (t2 > 0.0f && t2 < hit_t) {
            hit_t = t2;
        }

        if (hit_t < closest_t) {
            closest_t = hit_t;
            closest_sphere = sphere;
        }
    }

    if (closest_t == INFINITY) {
        return (CGFS_Color){0, 0, 0, 255};
    }

    CGFS_Vec3 hit_pos = vec3_add(ray->start, vec3_mul(ray->direction, closest_t));
    CGFS_Vec3 normal = vec3_sub(hit_pos, closest_sphere.center);
    CGFS_Vec3 view_dir = vec3_norm(vec3_sub(ray->start, hit_pos));

    return _calculate_ray_sphere_lighting(
        hit_pos,
        normal,
        view_dir,
        ambient_light,
        point_lights,
        point_light_count,
        directional_light,
        closest_sphere.color,
        closest_sphere.specular
    );
}