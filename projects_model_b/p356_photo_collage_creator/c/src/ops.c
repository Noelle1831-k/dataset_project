#include "common.h"

void ops_init(OperationEngine *engine, Registry *registry) {
    engine->registry = registry;
}

ErrorCode ops_create(OperationEngine *engine, const char *canvas_id, int width,
                     int height, int background) {
    Canvas canvas;
    ErrorCode status = dom_canvas(canvas_id, width, height, background, &canvas);
    if (status != EC_NONE) {
        return status;
    }
    return reg_add_canvas(engine->registry, &canvas);
}

ErrorCode ops_place(OperationEngine *engine, const char *canvas_id, const char *image_id,
                    int x, int y, int w, int h) {
    Canvas *canvas = NULL;
    ErrorCode status = reg_canvas(engine->registry, canvas_id, &canvas);
    if (status != EC_NONE) {
        return status;
    }
    Placement placement;
    status = dom_placement(canvas, image_id, x, y, w, h, &placement);
    if (status != EC_NONE) {
        return status;
    }
    Placement *existing = NULL;
    if (reg_image(canvas, image_id, &existing) == EC_NONE) {
        return EC_DUP;
    }
    status = jrn_record(canvas);
    if (status != EC_NONE) {
        return status;
    }
    return reg_add_image(canvas, &placement);
}

ErrorCode ops_adjust(OperationEngine *engine, const char *canvas_id, const char *image_id,
                     const char *field, int value) {
    Canvas *canvas = NULL;
    ErrorCode status = reg_canvas(engine->registry, canvas_id, &canvas);
    if (status != EC_NONE) {
        return status;
    }
    Placement *placement = NULL;
    status = reg_image(canvas, image_id, &placement);
    if (status != EC_NONE) {
        return status;
    }
    int x = placement->x;
    int y = placement->y;
    int w = placement->w;
    int h = placement->h;
    if (strcmp(field, "rotation") == 0) {
        status = dom_rotation(value);
    } else if (strcmp(field, "border") == 0) {
        status = value > MAX_BORDER ? EC_RANGE : EC_NONE;
    } else if (strcmp(field, "x") == 0 || strcmp(field, "y") == 0 ||
               strcmp(field, "w") == 0 || strcmp(field, "h") == 0) {
        if (strcmp(field, "x") == 0) {
            x = value;
        } else if (strcmp(field, "y") == 0) {
            y = value;
        } else if (strcmp(field, "w") == 0) {
            w = value;
        } else {
            h = value;
        }
        status = dom_fits(canvas, x, y, w, h) ? EC_NONE : EC_RANGE;
    } else {
        status = EC_ARG;
    }
    if (status != EC_NONE) {
        return status;
    }
    status = jrn_record(canvas);
    if (status != EC_NONE) {
        return status;
    }
    if (strcmp(field, "rotation") == 0) {
        placement->rotation = value;
    } else if (strcmp(field, "border") == 0) {
        placement->border = value;
    } else if (strcmp(field, "x") == 0) {
        placement->x = value;
    } else if (strcmp(field, "y") == 0) {
        placement->y = value;
    } else if (strcmp(field, "w") == 0) {
        placement->w = value;
    } else {
        placement->h = value;
    }
    return EC_NONE;
}

ErrorCode ops_remove(OperationEngine *engine, const char *canvas_id, const char *image_id) {
    Canvas *canvas = NULL;
    ErrorCode status = reg_canvas(engine->registry, canvas_id, &canvas);
    if (status != EC_NONE) {
        return status;
    }
    Placement *placement = NULL;
    status = reg_image(canvas, image_id, &placement);
    if (status != EC_NONE) {
        return status;
    }
    status = jrn_record(canvas);
    if (status != EC_NONE) {
        return status;
    }
    Placement removed;
    return reg_drop_image(canvas, image_id, &removed);
}

ErrorCode ops_rollback(OperationEngine *engine, const char *canvas_id, int steps, int *count) {
    Canvas *canvas = NULL;
    ErrorCode status = reg_canvas(engine->registry, canvas_id, &canvas);
    if (status != EC_NONE) {
        return status;
    }
    return jrn_rollback(canvas, steps, count);
}
