#include "vec.h"

CGFS_Vec3 vec3_add(CGFS_Vec3 first, CGFS_Vec3 second) {
    return (CGFS_Vec3){first.x + second.x, first.y + second.y, first.z + second.z};
}

CGFS_Vec3 vec3_sub(CGFS_Vec3 first, CGFS_Vec3 second) {
    return (CGFS_Vec3){first.x - second.x, first.y - second.y, first.z - second.z};
}

CGFS_Vec3 vec3_mul(CGFS_Vec3 first, float second) {
    return (CGFS_Vec3){first.x * second, first.y * second, first.z * second};
}

CGFS_Vec3 vec3_div(CGFS_Vec3 first, float second) {
    return (CGFS_Vec3){first.x / second, first.y / second, first.z / second};
}

float vec3_dot(CGFS_Vec3 first, CGFS_Vec3 second) {
    return first.x * second.x + first.y * second.y + first.z * second.z;
}

float vec3_len(CGFS_Vec3 vec) {
    return sqrtf(vec3_dot(vec, vec));
}

CGFS_Vec3 vec3_norm(CGFS_Vec3 vec) {
    return vec3_div(vec, vec3_len(vec));
}