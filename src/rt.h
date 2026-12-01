#ifndef _RT_H
#define _RT_H

#include "vec.h"

typedef struct CGFS_Ray {
    CGFS_Vec3 start;
    CGFS_Vec3 direction;
} CGFS_Ray;

typedef struct CGFS_AmbientLight {
    float intensity;
} CGFS_AmbientLight;

typedef struct CGFS_PointLight {
    float intensity;
    CGFS_Vec3 position;
} CGFS_PointLight;

typedef struct CGFS_DirectionalLight {
    float intensity;
    CGFS_Vec3 direction;
} CGFS_DirectionalLight;

typedef struct CGFS_Color {
    unsigned char r, g, b, a;
} CGFS_Color;

typedef struct CGFS_Sphere {
    CGFS_Vec3 center;
    float radius;
    CGFS_Color color;
    float specular;
} CGFS_Sphere;

CGFS_Color ray_trace_sphere(CGFS_Ray* ray, CGFS_AmbientLight* ambient_light, CGFS_PointLight* point_lights, size_t point_light_count, CGFS_DirectionalLight* directional_light, CGFS_Sphere* spheres, size_t sphere_count);

#endif