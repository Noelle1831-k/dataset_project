#include "app.h"

void engine_init(Engine *engine) {
    engine->active = false;
    engine->canvas.width = 0;
    engine->canvas.height = 0;
    engine->canvas.style = 0;
    engine->canvas.colors = NULL;
    engine->canvas.owners = NULL;
    engine->canvas.tile_count = 0;
    engine->canvas.history_count = 0;
}

void canvas_clear_history(Canvas *canvas) {
    for (int index = 0; index < canvas->history_count; index += 1) {
        free(canvas->history[index].colors);
        free(canvas->history[index].owners);
        canvas->history[index].colors = NULL;
        canvas->history[index].owners = NULL;
    }
    canvas->history_count = 0;
}

void engine_reset(Engine *engine, int width, int height, int style) {
    Canvas *canvas = &engine->canvas;
    canvas_clear_history(canvas);
    free(canvas->colors);
    free(canvas->owners);
    int cells = width * height;
    canvas->colors = (int *)calloc((size_t)cells, sizeof(int));
    canvas->owners = (int *)calloc((size_t)cells, sizeof(int));
    canvas->width = width;
    canvas->height = height;
    canvas->style = style;
    canvas->tile_count = 0;
    engine->active = true;
}

void engine_free(Engine *engine) {
    canvas_clear_history(&engine->canvas);
    free(engine->canvas.colors);
    free(engine->canvas.owners);
    engine->canvas.colors = NULL;
    engine->canvas.owners = NULL;
    engine->active = false;
}

Tile *tile_lookup(Canvas *canvas, const char *tid) {
    for (int index = 0; index < canvas->tile_count; index += 1) {
        if (strcmp(canvas->tiles[index].id, tid) == 0) {
            return &canvas->tiles[index];
        }
    }
    return NULL;
}

int tile_register(Canvas *canvas, const char *tid, int color, int width, int height, int focus, bool *created) {
    Tile *existing = tile_lookup(canvas, tid);
    if (existing != NULL) {
        existing->color = color;
        existing->width = width;
        existing->height = height;
        existing->focus = focus;
        *created = false;
        return (int)(existing - canvas->tiles) + 1;
    }
    if (canvas->tile_count >= MAX_TILES) {
        *created = false;
        return 0;
    }
    Tile *tile = &canvas->tiles[canvas->tile_count];
    snprintf(tile->id, sizeof(tile->id), "%s", tid);
    tile->color = color;
    tile->width = width;
    tile->height = height;
    tile->focus = focus;
    canvas->tile_count += 1;
    *created = true;
    return canvas->tile_count;
}
