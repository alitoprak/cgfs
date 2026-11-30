#ifndef _CANVAS_H
#define _CANVAS_H

typedef struct CGFS_Canvas {
    int width, height;
    bool began_drawing;
    struct Image* image;
    struct Texture* texture;
} CGFS_Canvas;

CGFS_Canvas* canvas_create(int width, int height);
void canvas_destroy(CGFS_Canvas** canvas);

bool canvas_update(CGFS_Canvas* canvas);
void canvas_put_pixel(CGFS_Canvas* canvas, int x, int y, unsigned char r, unsigned char g, unsigned char b, unsigned char a);

#endif