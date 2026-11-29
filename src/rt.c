#include "rt.h"

#include <float.h>

bool ray_intersect_sphere(CGFS_Ray* ray, CGFS_Sphere* sphere, float* solution1, float* solution2) {
    float a = vec3_dot(ray->direction, ray->direction);
    float b = 2 * vec3_dot(ray->direction, vec3_sub(ray->start, sphere->center));
    float c = vec3_dot(vec3_sub(ray->start, sphere->center), vec3_sub(ray->start, sphere->center)) - sphere->radius * sphere->radius;
    float discriminant = b * b - 4 * a * c;
    if (discriminant < 0) {
        return false;
    }

    *solution1 = (-b + sqrtf(discriminant)) / 2 * a;
    *solution2 = (-b - sqrtf(discriminant)) / 2 * a;
    if (*solution1 < 0 && *solution2 < 0) {
        return false;
    }

    return true;
}

unsigned int ray_trace_sphere(CGFS_Ray* ray, CGFS_Sphere* spheres, size_t sphere_count) {
    float closest_solution = FLT_MAX;
    CGFS_Sphere closest_sphere = (CGFS_Sphere){
        .color = 0x000000FF
    };

    for (size_t i = 0; i < sphere_count; i++) {
        CGFS_Sphere sphere = spheres[i];

        float solution1, solution2;
        if (!ray_intersect_sphere(ray, &sphere, &solution1, &solution2)) {
            continue;
        }

        if (solution1 < closest_solution || solution2 < closest_solution) {
            closest_sphere = sphere;
        } else {
            continue;
        }

        closest_solution = solution1 < solution2 ? solution1 : solution2;
    }
    
    return closest_sphere.color;
}