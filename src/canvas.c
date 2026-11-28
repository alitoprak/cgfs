#include "canvas.h"

#include <stdlib.h>
#include <raylib.h>
#include <assert.h>

CGFS_Canvas* canvas_create(int width, int height) {
    CGFS_Canvas* canvas = malloc(sizeof(CGFS_Canvas));
    if (!canvas) {
        return NULL;
    }

    canvas->width = width;
    canvas->height = height;

    SetTraceLogLevel(LOG_NONE);
    InitWindow(canvas->width, canvas->height, "Canvas");

    return canvas;
}

void canvas_destroy(CGFS_Canvas** canvas) {
    assert(canvas && *canvas);

    CloseWindow();

    free(*canvas);
    *canvas = NULL;
}

bool canvas_update(CGFS_Canvas* canvas) {
    assert(canvas);

    if (canvas->began_drawing) {
        DrawFPS(4, 4);
        EndDrawing();
        canvas->began_drawing = false;
    }

    canvas->began_drawing = true;

    BeginDrawing();
    ClearBackground((Color){0, 0, 0, 255});

    return !WindowShouldClose();
}

void canvas_put_pixel(CGFS_Canvas* canvas, int x, int y, unsigned int color) {
    assert(canvas);
    
    x = x + canvas->width / 2;
    y = -y + canvas->height / 2;
    DrawPixel(
        x, y,
        (Color){
            (color & 0xFF000000) >> 24,
            (color & 0x00FF0000) >> 16,
            (color & 0x0000FF00) >> 8,
            color & 0x000000FF
        }
    );
}