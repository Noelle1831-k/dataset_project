#include "app.h"

static int compare_id(const void *left, const void *right) {
    const Shape *a = (const Shape *)left;
    const Shape *b = (const Shape *)right;
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

static void print_shape(const Shape *shape) {
    printf("SHAPE %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",
        shape->id, shape->layer, shape->x, shape->y, shape->w, shape->h,
        shape->color, shape->opacity, shape_area(shape));
}

void query_list(State *state, char **args, int count) {
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long layer = 0;
    if (!parse_integer(args[0], &layer)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (layer != -1 && !in_range(layer, 0, 9)) {
        printf("ERR DOMAIN\n");
        return;
    }
    Shape selected[MAX_SHAPES];
    size_t selected_count = 0;
    for (size_t index = 0; index < state->count; index += 1) {
        Shape shape = state->shapes[index];
        if (layer == -1 || shape.layer == layer) {
            selected[selected_count] = shape;
            selected_count += 1;
        }
    }
    qsort(selected, selected_count, sizeof(Shape), compare_id);
    printf("COUNT %zu\n", selected_count);
    for (size_t index = 0; index < selected_count; index += 1) {
        print_shape(&selected[index]);
    }
}
