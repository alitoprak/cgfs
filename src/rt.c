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

bool _ray_intersect_sphere(CGFS_Ray* ray, CGFS_Sphere* sphere, float* solution1, float* solution2) {
    CGFS_Vec3 oc = vec3_sub(ray->start, sphere->center);
    float a = vec3_dot(ray->direction, ray->direction);
    float b = 2.0f * vec3_dot(ray->direction, oc);
    float c = vec3_dot(oc, oc) - sphere->radius * sphere->radius;
    float discriminant = b * b - 4.0f * a * c;
    if (discriminant < 0.0f) {
        return false;
    }

    float sqrt_disc = sqrtf(discriminant);
    *solution1 = (-b + sqrt_disc) / (2.0f * a);
    *solution2 = (-b - sqrt_disc) / (2.0f * a);
    if (*solution1 <= 0.0f && *solution2 <= 0.0f) {
        return false;
    }

    return true;
}

CGFS_Color _calculate_ray_sphere_lighting(CGFS_Vec3 ray_sphere_position, CGFS_Vec3 ray_sphere_normal, CGFS_AmbientLight* ambient_light, CGFS_PointLight* point_lights, size_t point_light_count, CGFS_DirectionalLight* directional_light, CGFS_Color sphere_color) {
    float final_intensity = ambient_light->intensity;
    for (size_t i = 0; i < point_light_count; i++) {
        CGFS_PointLight point_light = point_lights[i];
        CGFS_Vec3 point_light_direction = vec3_sub(point_light.position, ray_sphere_position);
        float denom = sqrtf(vec3_dot(ray_sphere_normal, ray_sphere_normal)) * sqrtf(vec3_dot(point_light_direction, point_light_direction));
        if (denom > 0.0f) {
            final_intensity += point_light.intensity * fmaxf(0.0f, vec3_dot(ray_sphere_normal, point_light_direction) / denom);
        }
    }
    float dir_denom = sqrtf(vec3_dot(ray_sphere_normal, ray_sphere_normal)) * sqrtf(vec3_dot(directional_light->direction, directional_light->direction));
    if (dir_denom > 0.0f) {
        final_intensity += directional_light->intensity * fmaxf(0.0f, vec3_dot(ray_sphere_normal, directional_light->direction) / dir_denom);
    }
    final_intensity = _clamp_float(final_intensity, 0.0f, 1.0f);
    CGFS_Color final_color = (CGFS_Color){
        .r = (unsigned char)_clamp_float(sphere_color.r * final_intensity, 0.0f, 255.0f),
        .g = (unsigned char)_clamp_float(sphere_color.g * final_intensity, 0.0f, 255.0f),
        .b = (unsigned char)_clamp_float(sphere_color.b * final_intensity, 0.0f, 255.0f),
        .a = 255,
    };
    return final_color;
}

CGFS_Color ray_trace_sphere(CGFS_Ray* ray, CGFS_AmbientLight* ambient_light, CGFS_PointLight* point_lights, size_t point_light_count, CGFS_DirectionalLight* directional_light, CGFS_Sphere* spheres, size_t sphere_count) {
    float closest_solution = INFINITY;
    CGFS_Sphere closest_sphere;

    for (size_t i = 0; i < sphere_count; i++) {
        CGFS_Sphere sphere = spheres[i];

        float solution1, solution2;
        if (!_ray_intersect_sphere(ray, &sphere, &solution1, &solution2)) {
            continue;
        }

        float hit_t = INFINITY;
        if (solution1 > 0.0f && solution1 < hit_t) {
            hit_t = solution1;
        }
        if (solution2 > 0.0f && solution2 < hit_t) {
            hit_t = solution2;
        }

        if (hit_t < closest_solution) {
            closest_solution = hit_t;
            closest_sphere = sphere;
        }
    }

    if (closest_solution == INFINITY) {
        return (CGFS_Color){0, 0, 0, 255};
    }

    CGFS_Vec3 ray_sphere_position = vec3_add(ray->start, vec3_mul(ray->direction, closest_solution));
    CGFS_Vec3 ray_sphere_normal = vec3_sub(ray_sphere_position, closest_sphere.center);
    
    return _calculate_ray_sphere_lighting(ray_sphere_position, ray_sphere_normal, ambient_light, point_lights, point_light_count, directional_light, closest_sphere.color);
}