#include "app.h"

static int compare_by_id(const void *left, const void *right) {
    const Body *first = (const Body *)left;
    const Body *second = (const Body *)right;
    return strcmp(first->id, second->id);
}

void print_list(Store *state, const char *type, int max_dist, int has_max) {
    Body sorted[MAX_BODIES];
    for (int index = 0; index < state->count; index += 1) {
        copy_body(&sorted[index], &state->items[index]);
    }
    qsort(sorted, (size_t)state->count, sizeof(Body), compare_by_id);
    int shown = 0;
    for (int index = 0; index < state->count; index += 1) {
        Body *body = &sorted[index];
        if (strcmp(type, "ALL") != 0 && strcmp(body->type, type) != 0) {
            continue;
        }
        if (has_max && body->dist > max_dist) {
            continue;
        }
        printf("%s %s %s %d %d %d %d\n", body->id, body->name, body->type,
               body->dist, body->radius, body->moons, body_score(body));
        shown += 1;
    }
    printf("END %d\n", shown);
}
