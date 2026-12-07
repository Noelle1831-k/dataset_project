#include "app.h"

static int int_cmp(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return a - b;
}

int connected_components(State *state) {
    Store *store = &state->store;
    int len = store->len;
    bool *seen = (bool *)calloc((size_t)(len > 0 ? len : 1), sizeof(bool));
    int *stack = (int *)calloc((size_t)(len > 0 ? len : 1), sizeof(int));
    int *scratch = (int *)calloc((size_t)(len > 0 ? len : 1), sizeof(int));
    if (seen == NULL || stack == NULL || scratch == NULL) {
        fprintf(stderr, "ERR MEMORY\n");
        exit(1);
    }
    int components = 0;
    for (int origin = 0; origin < len; origin++) {
        if (!store->slots[origin].alive || seen[origin]) {
            continue;
        }
        components += 1;
        int top = 0;
        stack[top] = origin;
        top += 1;
        seen[origin] = true;
        while (top > 0) {
            top -= 1;
            int current = stack[top];
            int found = neighbors_at(state, current, scratch);
            for (int index = 0; index < found; index++) {
                int other = scratch[index];
                if (seen[other]) {
                    continue;
                }
                seen[other] = true;
                stack[top] = other;
                top += 1;
            }
        }
    }
    free(seen);
    free(stack);
    free(scratch);
    return components;
}

void enum_counts(State *state, int field, int size, int *counts) {
    Store *store = &state->store;
    for (int slot = 0; slot < store->len; slot++) {
        if (!store->slots[slot].alive) {
            continue;
        }
        Note *note = &store->slots[slot];
        int index = note->tmpl;
        if (field == 1) {
            index = note->color;
        } else if (field == 2) {
            index = note->font;
        }
        if (index >= 0 && index < size) {
            counts[index] += 1;
        }
    }
}

void cmd_stats(State *state, char **args, int argc) {
    (void)args;
    if (argc != 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    Store *store = &state->store;
    int count = note_count(state);
    int total = 0;
    int *priorities = (int *)calloc((size_t)(count > 0 ? count : 1), sizeof(int));
    if (priorities == NULL) {
        fprintf(stderr, "ERR MEMORY\n");
        exit(1);
    }
    int cursor = 0;
    for (int slot = 0; slot < store->len; slot++) {
        if (!store->slots[slot].alive) {
            continue;
        }
        total += store->slots[slot].priority;
        priorities[cursor] = store->slots[slot].priority;
        cursor += 1;
    }
    int average = count > 0 ? total / count : 0;
    qsort(priorities, (size_t)count, sizeof(int), int_cmp);
    int median = count > 0 ? priorities[(count - 1) / 2] : 0;
    char hub_id[MAX_ID + 1];
    int hub_degree = 0;
    pick_hub(state, hub_id, &hub_degree);
    int templates[TEMPLATE_COUNT] = {0, 0, 0};
    int colors[COLOR_COUNT] = {0, 0, 0, 0, 0};
    int fonts[FONT_COUNT] = {0, 0, 0};
    enum_counts(state, 0, TEMPLATE_COUNT, templates);
    enum_counts(state, 1, COLOR_COUNT, colors);
    enum_counts(state, 2, FONT_COUNT, fonts);
    printf("STATS\n");
    printf("NOTES %d\n", count);
    printf("LINKS %d\n", edge_count(state));
    printf("AVGPRI %d\n", average);
    printf("MEDIAN %d\n", median);
    printf("HUB %s %d\n", hub_id, hub_degree);
    printf("COMPONENTS %d\n", connected_components(state));
    printf("TEMPLATES");
    for (int index = 0; index < TEMPLATE_COUNT; index++) {
        printf(" %d", templates[index]);
    }
    printf("\nCOLORS");
    for (int index = 0; index < COLOR_COUNT; index++) {
        printf(" %d", colors[index]);
    }
    printf("\nFONTS");
    for (int index = 0; index < FONT_COUNT; index++) {
        printf(" %d", fonts[index]);
    }
    printf("\n");
    free(priorities);
}
