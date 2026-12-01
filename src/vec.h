#ifndef _VEC_H
#define _VEC_H

#include <math.h>

typedef struct CGFS_Vec3 {
    float x, y, z;
} CGFS_Vec3;

#define MAKE_VEC3(_x, _y, _z) (CGFS_Vec3){.x = _x, .y = _y, .z = _z}
#define FORMAT_VEC3(vec) vec.x, vec.y, vec.z

CGFS_Vec3 vec3_add(CGFS_Vec3 first, CGFS_Vec3 second);
CGFS_Vec3 vec3_sub(CGFS_Vec3 first, CGFS_Vec3 second);
CGFS_Vec3 vec3_mul(CGFS_Vec3 first, float second);
CGFS_Vec3 vec3_div(CGFS_Vec3 first, float second);
float vec3_dot(CGFS_Vec3 first, CGFS_Vec3 second);
float vec3_len(CGFS_Vec3 vec);
CGFS_Vec3 vec3_norm(CGFS_Vec3 vec);

#endif
