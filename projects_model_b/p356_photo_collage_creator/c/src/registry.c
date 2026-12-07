#include "common.h"

static ErrorCode reg_reserve_placements(Canvas *canvas, int needed) {
    if (canvas->capacity >= needed) {
        return EC_NONE;
    }
    int capacity = canvas->capacity > 0 ? canvas->capacity * 2 : 8;
    while (capacity < needed) {
        capacity *= 2;
    }
    Placement *grown = (Placement *)realloc(canvas->placements,
                                            (size_t)capacity * sizeof(Placement));
    if (grown == NULL) {
        return EC_STATE;
    }
    canvas->placements = grown;
    canvas->capacity = capacity;
    return EC_NONE;
}

ErrorCode reg_add_canvas(Registry *registry, const Canvas *canvas) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].canvas_id, canvas->canvas_id) == 0) {
            return EC_DUP;
        }
    }
    if (registry->count >= registry->capacity) {
        int capacity = registry->capacity > 0 ? registry->capacity * 2 : 4;
        Canvas *grown = (Canvas *)realloc(registry->items,
                                          (size_t)capacity * sizeof(Canvas));
        if (grown == NULL) {
            return EC_STATE;
        }
        registry->items = grown;
        registry->capacity = capacity;
    }
    registry->items[registry->count] = *canvas;
    registry->count++;
    return EC_NONE;
}

ErrorCode reg_canvas(Registry *registry, const char *canvas_id, Canvas **out) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].canvas_id, canvas_id) == 0) {
            *out = &registry->items[index];
            return EC_NONE;
        }
    }
    return EC_NOT_FOUND;
}

ErrorCode reg_image(Canvas *canvas, const char *image_id, Placement **out) {
    for (int index = 0; index < canvas->count; index++) {
        if (strcmp(canvas->placements[index].image_id, image_id) == 0) {
            *out = &canvas->placements[index];
            return EC_NONE;
        }
    }
    return EC_NOT_FOUND;
}

ErrorCode reg_add_image(Canvas *canvas, const Placement *placement) {
    for (int index = 0; index < canvas->count; index++) {
        if (strcmp(canvas->placements[index].image_id, placement->image_id) == 0) {
            return EC_DUP;
        }
    }
    ErrorCode status = reg_reserve_placements(canvas, canvas->count + 1);
    if (status != EC_NONE) {
        return status;
    }
    canvas->placements[canvas->count] = *placement;
    canvas->count++;
    return EC_NONE;
}

ErrorCode reg_drop_image(Canvas *canvas, const char *image_id, Placement *out) {
    for (int index = 0; index < canvas->count; index++) {
        if (strcmp(canvas->placements[index].image_id, image_id) == 0) {
            *out = canvas->placements[index];
            if (index + 1 < canvas->count) {
                memmove(&canvas->placements[index], &canvas->placements[index + 1],
                        (size_t)(canvas->count - index - 1) * sizeof(Placement));
            }
            canvas->count--;
            return EC_NONE;
        }
    }
    return EC_NOT_FOUND;
}

int reg_total_images(const Registry *registry) {
    int total = 0;
    for (int index = 0; index < registry->count; index++) {
        total += registry->items[index].count;
    }
    return total;
}
