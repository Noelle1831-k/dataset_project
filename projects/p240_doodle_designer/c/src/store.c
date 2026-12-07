#include "app.h"

Doodle *doodle_new(int width, int height) {
    Doodle *doodle = (Doodle *)calloc(1, sizeof(Doodle));
    if (doodle == NULL) {
        return NULL;
    }
    doodle->current.width = width;
    doodle->current.height = height;
    doodle->current.layer_count = 0;
    doodle->current.stroke_count = 0;
    doodle->history_count = 0;
    return doodle;
}

void doodle_free(Doodle *doodle) {
    if (doodle != NULL) {
        free(doodle);
    }
}

void doodle_reset(Doodle *doodle) {
    doodle->current.layer_count = 0;
    doodle->current.stroke_count = 0;
    doodle->history_count = 0;
}

int layer_index(const Doodle *doodle, int layer_id) {
    int index = 0;
    while (index < doodle->current.layer_count) {
        if (doodle->current.layers[index].id == layer_id) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Layer *find_layer(Doodle *doodle, int layer_id) {
    int index = layer_index(doodle, layer_id);
    if (index < 0) {
        return NULL;
    }
    return &doodle->current.layers[index];
}

Stroke *find_stroke(Doodle *doodle, int stroke_id) {
    int index = 0;
    while (index < doodle->current.stroke_count) {
        if (doodle->current.strokes[index].id == stroke_id) {
            return &doodle->current.strokes[index];
        }
        index += 1;
    }
    return NULL;
}
