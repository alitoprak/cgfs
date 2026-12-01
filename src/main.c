#include "canvas.h"
#include "rt.h"

const int k_canvas_width = 1024;
const int k_canvas_height = 1024;

typedef struct CGFS_Camera {
    CGFS_Vec3 position;
} CGFS_Camera;

typedef struct CGFS_Viewport {
    float width, height;
    float distance;
} CGFS_Viewport;

CGFS_Vec3 canvas_to_viewport_coordinates(const CGFS_Camera* camera, int canvas_x, int canvas_y, const CGFS_Viewport* viewport) {
    return MAKE_VEC3(camera->position.x + canvas_x * viewport->width / k_canvas_width, camera->position.y + canvas_y * viewport->height / k_canvas_height, camera->position.z + viewport->distance);
}

int main(int arg_count, char** args) {
    CGFS_Canvas* canvas = canvas_create(k_canvas_width, k_canvas_height);
    if (!canvas) {
        return 1;
    }

    CGFS_Camera camera = (CGFS_Camera){
        .position = MAKE_VEC3(0.0f, 0.0f, 0.0f)
    };

    CGFS_Viewport viewport = (CGFS_Viewport){
        .width = 1.0f,
        .height = 1.0f,
        .distance = 1.0f
    };

    CGFS_AmbientLight ambient_light = (CGFS_AmbientLight){
        .intensity = 0.2f
    };

    CGFS_PointLight point_lights[] = {
        (CGFS_PointLight){
            .intensity = 0.6f,
            .position = MAKE_VEC3(2.0f, 1.0f, 0.0f)
        }
    };

    CGFS_DirectionalLight directional_light = (CGFS_DirectionalLight){
        .intensity = 0.2f,
        .direction = MAKE_VEC3(1.0f, 4.0f, 4.0f)
    };

    CGFS_Sphere sphere[] = {
        (CGFS_Sphere){
            .center = MAKE_VEC3(0.0f, -1.0f, 3.0f),
            .radius = 1.0f,
            .color = (CGFS_Color){255, 0, 0, 255},
            .specular = 500
        },
        (CGFS_Sphere){
            .center = MAKE_VEC3(2.0f, 0.0f, 4.0f),
            .radius = 1.0f,
            .color = (CGFS_Color){0, 255, 0, 255},
            .specular = 500
        },
        (CGFS_Sphere){
            .center = MAKE_VEC3(-2.0f, 0.0f, 4.0f),
            .radius = 1.0f,
            .color = (CGFS_Color){0, 0, 255, 255},
            .specular = 10
        },
        (CGFS_Sphere){
            .center = MAKE_VEC3(0.0f, -5001.0f, 0.0f),
            .radius = 5000.0f,
            .color = (CGFS_Color){255, 255, 0, 255},
            .specular = 1000
        }
    };

    while (canvas_update(canvas)) {
        for (int canvas_y = -k_canvas_height / 2 + 1; canvas_y < k_canvas_height / 2; canvas_y++) {
            for (int canvas_x = -k_canvas_width / 2; canvas_x < k_canvas_width / 2; canvas_x++) {
                CGFS_Vec3 ray_target = canvas_to_viewport_coordinates(&camera, canvas_x, canvas_y, &viewport);
                CGFS_Ray ray = (CGFS_Ray){
                    .start = camera.position,
                    .direction = vec3_sub(ray_target, camera.position)
                };
                CGFS_Color ray_trace_result = ray_trace_sphere(&ray, &ambient_light, point_lights, 1, &directional_light, sphere, 4);
                canvas_put_pixel(canvas, canvas_x, canvas_y, ray_trace_result.r, ray_trace_result.g, ray_trace_result.b, ray_trace_result.a);
            }
        }
    }
    
    canvas_destroy(&canvas);
    return 0;
}