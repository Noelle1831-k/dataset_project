#include "app.h"

void apply_grid(State *state, char tokens[][TOKEN_MAX], int count) {
    int cell = 0;
    int status;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    status = parse_int(tokens[1], 0, GRID_MAX, &cell);
    if (status != OK_STATUS) {
        printf("%s\n", int_error(status));
        return;
    }
    history_push(state, "GRID");
    state->grid = cell;
    printf("OK GRID %d\n", cell);
}

void apply_define(State *state, char tokens[][TOKEN_MAX], int count) {
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int layer = 0;
    int status;
    Shape *item;
    if (count != 7) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    status = parse_int(tokens[2], 0, COORD_MAX, &x);
    if (status == OK_STATUS) {
        status = parse_int(tokens[3], 0, COORD_MAX, &y);
    }
    if (status == OK_STATUS) {
        status = parse_int(tokens[4], 1, LAYOUT_SIZE_MAX, &w);
    }
    if (status == OK_STATUS) {
        status = parse_int(tokens[5], 1, LAYOUT_SIZE_MAX, &h);
    }
    if (status == OK_STATUS) {
        status = parse_int(tokens[6], 0, LAYER_MAX, &layer);
    }
    if (status != OK_STATUS) {
        printf("%s\n", int_error(status));
        return;
    }
    if (find_index(state, tokens[1]) >= 0) {
        printf("ERR DUPLICATE\n");
        return;
    }
    if (state->count >= MAX_SHAPES) {
        printf("ERR LIMIT\n");
        return;
    }
    history_push(state, "DEFINE");
    item = &state->shapes[state->count];
    memcpy(item->id, tokens[1], strlen(tokens[1]) + 1);
    item->x = x;
    item->y = y;
    item->w = w;
    item->h = h;
    item->layer = layer;
    state->count += 1;
    printf("OK DEFINE %s\n", tokens[1]);
}

void apply_move(State *state, char tokens[][TOKEN_MAX], int count) {
    int x = 0;
    int y = 0;
    int status;
    int index;
    if (count != 4) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    status = parse_int(tokens[2], 0, COORD_MAX, &x);
    if (status == OK_STATUS) {
        status = parse_int(tokens[3], 0, COORD_MAX, &y);
    }
    if (status != OK_STATUS) {
        printf("%s\n", int_error(status));
        return;
    }
    index = find_index(state, tokens[1]);
    if (index < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    history_push(state, "MOVE");
    state->shapes[index].x = x;
    state->shapes[index].y = y;
    printf("OK MOVE %s\n", tokens[1]);
}

void apply_resize(State *state, char tokens[][TOKEN_MAX], int count) {
    int w = 0;
    int h = 0;
    int status;
    int index;
    if (count != 4) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    status = parse_int(tokens[2], 1, LAYOUT_SIZE_MAX, &w);
    if (status == OK_STATUS) {
        status = parse_int(tokens[3], 1, LAYOUT_SIZE_MAX, &h);
    }
    if (status != OK_STATUS) {
        printf("%s\n", int_error(status));
        return;
    }
    index = find_index(state, tokens[1]);
    if (index < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    history_push(state, "RESIZE");
    state->shapes[index].w = w;
    state->shapes[index].h = h;
    printf("OK RESIZE %s\n", tokens[1]);
}

void apply_align(State *state, char tokens[][TOKEN_MAX], int count) {
    char axis[NAME_MAX];
    int anchor;
    int targets[MAX_SHAPES];
    int target_count = 0;
    int base;
    int index;
    int i;
    int len;
    if (count < 4) {
        printf("ERR ARG\n");
        return;
    }
    len = (int)strlen(tokens[1]);
    for (i = 0; i < len && i < NAME_MAX - 1; i += 1) {
        char ch = tokens[1][i];
        axis[i] = (ch >= 'a' && ch <= 'z') ? (char)(ch - 'a' + 'A') : ch;
    }
    axis[i] = '\0';
    if (strcmp(axis, "X") != 0 && strcmp(axis, "Y") != 0) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_id(tokens[2])) {
        printf("ERR ARG\n");
        return;
    }
    for (i = 3; i < count; i += 1) {
        if (!valid_id(tokens[i])) {
            printf("ERR ARG\n");
            return;
        }
    }
    anchor = find_index(state, tokens[2]);
    if (anchor < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    for (i = 3; i < count; i += 1) {
        index = find_index(state, tokens[i]);
        if (index < 0) {
            printf("ERR NOT_FOUND\n");
            return;
        }
        targets[target_count] = index;
        target_count += 1;
    }
    history_push(state, "ALIGN");
    base = (strcmp(axis, "X") == 0) ? state->shapes[anchor].x : state->shapes[anchor].y;
    for (i = 0; i < target_count; i += 1) {
        if (strcmp(axis, "X") == 0) {
            state->shapes[targets[i]].x = base;
        } else {
            state->shapes[targets[i]].y = base;
        }
    }
    printf("OK ALIGN %d\n", target_count);
}
