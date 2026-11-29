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
    
    canvas->image = malloc(sizeof(Image));
    if (!canvas->image) {
        free(canvas);
        return NULL;
    }

    canvas->texture = malloc(sizeof(Texture2D));
    if (!canvas->texture) {
        free(canvas->image);
        free(canvas);
        return NULL;
    }

    SetTraceLogLevel(LOG_NONE);
    InitWindow(canvas->width, canvas->height, "Canvas");

    *canvas->image = GenImageColor(canvas->width, canvas->height, (Color){0, 0, 0, 255});
    *canvas->texture = LoadTextureFromImage(*canvas->image);

    return canvas;
}

void canvas_destroy(CGFS_Canvas** canvas) {
    assert(canvas && *canvas);

    UnloadTexture(*(*canvas)->texture);
    free((*canvas)->texture);

    UnloadImage(*(*canvas)->image);
    free((*canvas)->image);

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

    UpdateTexture(*canvas->texture, canvas->image->data);
    DrawTexture(*canvas->texture, 0, 0, (Color){255, 255, 255, 255});

    return !WindowShouldClose();
}

void canvas_put_pixel(CGFS_Canvas* canvas, int x, int y, unsigned int color) {
    assert(canvas);
    
    x = x + canvas->width / 2;
    assert(x >= 0 || x < canvas->width);
    y = -y + canvas->height / 2;
    assert(y >= 0 || y < canvas->height);

    ((Color*)canvas->image->data)[y * canvas->width + x] = (Color){
        .r = (color & 0xFF000000) >> 24,
        .g = (color & 0x00FF0000) >> 16,
        .b = (color & 0x0000FF00) >> 8,
        .a = (color & 0x000000FF),
    };
}