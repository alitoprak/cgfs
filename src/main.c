#include "canvas.h"

const int k_canvas_width = 1280;
const int k_canvas_height = 720;

int main(int arg_count, char** args) {
    CGFS_Canvas* canvas = canvas_create(k_canvas_width, k_canvas_height);
    if (!canvas) {
        return 1;
    }

    while (canvas_update(canvas)) {
        
    }
    
    canvas_destroy(&canvas);
    return 0;
}