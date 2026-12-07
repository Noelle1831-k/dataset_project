#include "app.h"

typedef struct {
    int position;
    int id;
    Stroke stroke;
} OrderedStroke;

static int compare_stroke_id(const void *left, const void *right) {
    const Stroke *a = (const Stroke *)left;
    const Stroke *b = (const Stroke *)right;
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

static int compare_ordered(const void *left, const void *right) {
    const OrderedStroke *a = (const OrderedStroke *)left;
    const OrderedStroke *b = (const OrderedStroke *)right;
    if (a->position != b->position) {
        return a->position < b->position ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

void stroke_line(const Stroke *stroke) {
    char color[8];
    color_text(stroke->color, color);
    printf("STROKE %d layer=%d x1=%d y1=%d x2=%d y2=%d width=%d "
           "opacity=%d color=%s ink=%lld\n",
           stroke->id, stroke->layer, stroke->x1, stroke->y1, stroke->x2,
           stroke->y2, stroke->width, stroke->opacity, color, stroke->ink);
}

void get_stroke(Doodle *doodle, int stroke_id) {
    Stroke *stroke = find_stroke(doodle, stroke_id);
    if (stroke == NULL) {
        printf("ERR STROKE\n");
        return;
    }
    stroke_line(stroke);
}

void layer_view(Doodle *doodle, int layer_id) {
    int index = layer_index(doodle, layer_id);
    if (index < 0) {
        printf("ERR LAYER\n");
        return;
    }
    Layer *layer = &doodle->current.layers[index];
    printf("LAYER %d %s %d\n", layer->id, layer->name, index + 1);
    Stroke selected[MAX_STROKES];
    int count = 0;
    int cursor = 0;
    while (cursor < doodle->current.stroke_count) {
        if (doodle->current.strokes[cursor].layer == layer_id) {
            selected[count] = doodle->current.strokes[cursor];
            count += 1;
        }
        cursor += 1;
    }
    qsort(selected, (size_t)count, sizeof(Stroke), compare_stroke_id);
    int index2 = 0;
    while (index2 < count) {
        stroke_line(&selected[index2]);
        index2 += 1;
    }
}

void list_view(Doodle *doodle) {
    printf("LAYERS %d\n", doodle->current.layer_count);
    int index = 0;
    while (index < doodle->current.layer_count) {
        Layer *layer = &doodle->current.layers[index];
        printf("L %d %d %s\n", layer->id, index + 1, layer->name);
        index += 1;
    }
    printf("STROKES %d\n", doodle->current.stroke_count);
    OrderedStroke ordered[MAX_STROKES];
    int cursor = 0;
    while (cursor < doodle->current.stroke_count) {
        Stroke *stroke = &doodle->current.strokes[cursor];
        int position = layer_index(doodle, stroke->layer);
        ordered[cursor].position = position < 0 ? 9999 : position;
        ordered[cursor].id = stroke->id;
        ordered[cursor].stroke = *stroke;
        cursor += 1;
    }
    qsort(ordered, (size_t)doodle->current.stroke_count, sizeof(OrderedStroke),
          compare_ordered);
    cursor = 0;
    while (cursor < doodle->current.stroke_count) {
        stroke_line(&ordered[cursor].stroke);
        cursor += 1;
    }
}
