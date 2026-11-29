#ifndef _RT_H
#define _RT_H

#include "vec.h"

typedef struct CGFS_Ray {
    CGFS_Vec3 start;
    CGFS_Vec3 direction;
} CGFS_Ray;

typedef struct CGFS_Sphere {
    CGFS_Vec3 center;
    float radius;
    unsigned int color;
} CGFS_Sphere;

bool ray_intersect_sphere(CGFS_Ray* ray, CGFS_Sphere* sphere, float* solution1, float* solution2);
unsigned int ray_trace_sphere(CGFS_Ray* ray, CGFS_Sphere* spheres, size_t sphere_count);

#endif