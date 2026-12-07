#include "app.h"

const char *add_layer(Doodle *doodle, int layer_id, const char *name) {
    if (find_layer(doodle, layer_id) != NULL) {
        return "LAYER";
    }
    if (doodle->current.layer_count >= MAX_LAYERS) {
        return "RANGE";
    }
    remember(doodle);
    Layer *layer = &doodle->current.layers[doodle->current.layer_count];
    layer->id = layer_id;
    snprintf(layer->name, NAME_SIZE, "%s", name);
    doodle->current.layer_count += 1;
    return NULL;
}

const char *move_layer(Doodle *doodle, int layer_id, int position) {
    int index = layer_index(doodle, layer_id);
    if (index < 0) {
        return "LAYER";
    }
    int count = doodle->current.layer_count;
    if (position < 1 || position > count) {
        return "RANGE";
    }
    remember(doodle);
    Layer moved = doodle->current.layers[index];
    int cursor = index;
    while (cursor < count - 1) {
        doodle->current.layers[cursor] = doodle->current.layers[cursor + 1];
        cursor += 1;
    }
    cursor = count - 1;
    while (cursor > position - 1) {
        doodle->current.layers[cursor] = doodle->current.layers[cursor - 1];
        cursor -= 1;
    }
    doodle->current.layers[position - 1] = moved;
    return NULL;
}

const char *drop_layer(Doodle *doodle, int layer_id) {
    int index = layer_index(doodle, layer_id);
    if (index < 0) {
        return "LAYER";
    }
    remember(doodle);
    int cursor = index;
    while (cursor < doodle->current.layer_count - 1) {
        doodle->current.layers[cursor] = doodle->current.layers[cursor + 1];
        cursor += 1;
    }
    doodle->current.layer_count -= 1;
    int write = 0;
    int read = 0;
    while (read < doodle->current.stroke_count) {
        if (doodle->current.strokes[read].layer != layer_id) {
            doodle->current.strokes[write] = doodle->current.strokes[read];
            write += 1;
        }
        read += 1;
    }
    doodle->current.stroke_count = write;
    return NULL;
}

const char *draw_stroke(Doodle *doodle, int stroke_id, int layer_id, int x1,
                        int y1, int x2, int y2, int width, int opacity,
                        int color) {
    if (find_layer(doodle, layer_id) == NULL) {
        return "LAYER";
    }
    if (x1 < 0 || x1 >= doodle->current.width || x2 < 0 ||
        x2 >= doodle->current.width) {
        return "RANGE";
    }
    if (y1 < 0 || y1 >= doodle->current.height || y2 < 0 ||
        y2 >= doodle->current.height) {
        return "RANGE";
    }
    Stroke *existing = find_stroke(doodle, stroke_id);
    if (existing == NULL && doodle->current.stroke_count >= MAX_STROKES) {
        return "RANGE";
    }
    remember(doodle);
    long long area = 1LL * (abs(x2 - x1) + 1) * (abs(y2 - y1) + 1);
    long long ink = area * width * opacity / 10000;
    if (existing == NULL) {
        Stroke *stroke = &doodle->current.strokes[doodle->current.stroke_count];
        stroke->id = stroke_id;
        stroke->layer = layer_id;
        stroke->x1 = x1;
        stroke->y1 = y1;
        stroke->x2 = x2;
        stroke->y2 = y2;
        stroke->width = width;
        stroke->opacity = opacity;
        stroke->color = color;
        stroke->ink = ink;
        doodle->current.stroke_count += 1;
    } else {
        existing->layer = layer_id;
        existing->x1 = x1;
        existing->y1 = y1;
        existing->x2 = x2;
        existing->y2 = y2;
        existing->width = width;
        existing->opacity = opacity;
        existing->color = color;
        existing->ink = ink;
    }
    return NULL;
}

const char *erase_stroke(Doodle *doodle, int stroke_id) {
    int index = 0;
    while (index < doodle->current.stroke_count) {
        if (doodle->current.strokes[index].id == stroke_id) {
            break;
        }
        index += 1;
    }
    if (index == doodle->current.stroke_count) {
        return "STROKE";
    }
    remember(doodle);
    while (index < doodle->current.stroke_count - 1) {
        doodle->current.strokes[index] = doodle->current.strokes[index + 1];
        index += 1;
    }
    doodle->current.stroke_count -= 1;
    return NULL;
}
