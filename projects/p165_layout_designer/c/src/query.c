#include "app.h"

int select_ids(const State *state, int x, int y, int w, int h,
               char ids[][ID_MAX_LEN + 1]) {
    int count = 0;
    int index;
    for (index = 0; index < state->count; index += 1) {
        if (bbox_contains(&state->shapes[index], x, y, w, h)) {
            memcpy(ids[count], state->shapes[index].id,
                   strlen(state->shapes[index].id) + 1);
            count += 1;
        }
    }
    return count;
}

static void sort_ids(char ids[][ID_MAX_LEN + 1], int count) {
    int index = 1;
    while (index < count) {
        int cursor = index;
        char held[ID_MAX_LEN + 1];
        memcpy(held, ids[cursor], sizeof(held));
        while (cursor > 0 && strcmp(ids[cursor - 1], held) > 0) {
            memcpy(ids[cursor], ids[cursor - 1], sizeof(held));
            cursor -= 1;
        }
        memcpy(ids[cursor], held, sizeof(held));
        index += 1;
    }
}

void print_select(char ids[][ID_MAX_LEN + 1], int count) {
    int index;
    if (count == 0) {
        printf("SEL 0 -\n");
        return;
    }
    printf("SEL %d ", count);
    for (index = 0; index < count; index += 1) {
        if (index > 0) {
            printf(",");
        }
        printf("%s", ids[index]);
    }
    printf("\n");
}

void apply_select(State *state, char tokens[][TOKEN_MAX], int count) {
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int status;
    char ids[MAX_SHAPES][ID_MAX_LEN + 1];
    int found;
    if (count != 5) {
        printf("ERR ARG\n");
        return;
    }
    status = parse_int(tokens[1], 0, COORD_MAX, &x);
    if (status == OK_STATUS) {
        status = parse_int(tokens[2], 0, COORD_MAX, &y);
    }
    if (status == OK_STATUS) {
        status = parse_int(tokens[3], 1, LAYOUT_SIZE_MAX, &w);
    }
    if (status == OK_STATUS) {
        status = parse_int(tokens[4], 1, LAYOUT_SIZE_MAX, &h);
    }
    if (status != OK_STATUS) {
        printf("%s\n", int_error(status));
        return;
    }
    found = select_ids(state, x, y, w, h, ids);
    sort_ids(ids, found);
    print_select(ids, found);
}

void apply_export(State *state, char tokens[][TOKEN_MAX], int count) {
    Shape ordered[MAX_SHAPES];
    int held_index;
    int cursor;
    int index;
    Shape held;
    (void)tokens;
    if (count != 1) {
        printf("ERR ARG\n");
        return;
    }
    for (index = 0; index < state->count; index += 1) {
        ordered[index] = state->shapes[index];
    }
    held_index = 1;
    while (held_index < state->count) {
        cursor = held_index;
        held = ordered[cursor];
        while (cursor > 0 && strcmp(ordered[cursor - 1].id, held.id) > 0) {
            ordered[cursor] = ordered[cursor - 1];
            cursor -= 1;
        }
        ordered[cursor] = held;
        held_index += 1;
    }
    printf("EXPORT %d\n", state->count);
    for (index = 0; index < state->count; index += 1) {
        printf("SHAPE %s %d %d %d %d %d\n", ordered[index].id, ordered[index].x,
               ordered[index].y, ordered[index].w, ordered[index].h,
               ordered[index].layer);
    }
}
