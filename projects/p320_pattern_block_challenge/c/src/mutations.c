#include "app.h"

void cmd_add(AppState *state, const char *id, const char *shape, int size) {
    if (!state->initialized) {
        printf("ERR STATE\n");
        return;
    }
    if (!valid_id(id)) {
        printf("ERR ID\n");
        return;
    }
    if (!valid_shape(shape)) {
        printf("ERR SHAPE\n");
        return;
    }
    if (size < 1 || size > 5) {
        printf("ERR RANGE\n");
        return;
    }
    if (find_index(state, id) >= 0) {
        printf("ERR EXISTS\n");
        return;
    }
    if (state->piece_count >= MAX_PIECES) {
        printf("ERR CAP\n");
        return;
    }
    Piece piece;
    make_piece(&piece, id, shape, size);
    record_action(state, ACTION_ADD, &piece);
    state->pieces[state->piece_count] = piece;
    state->piece_count++;
    printf("OK ADD %s\n", id);
}

void cmd_place(AppState *state, const char *id, int x, int y, int rot) {
    if (!state->initialized) {
        printf("ERR STATE\n");
        return;
    }
    Piece *piece = find_piece(state, id);
    if (piece == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (rot < 0 || rot > 3) {
        printf("ERR RANGE\n");
        return;
    }
    Piece before = *piece;
    int old_x = piece->x;
    int old_y = piece->y;
    int old_rot = piece->rot;
    bool old_placed = piece->placed;
    if (old_placed) {
        clear_piece(state, piece);
    }
    int xs[MAX_CELLS];
    int ys[MAX_CELLS];
    int count = piece_cells(piece, x, y, rot, xs, ys);
    bool inside = true;
    for (int i = 0; i < count; i++) {
        if (xs[i] < 0 || ys[i] < 0 || xs[i] >= state->width ||
            ys[i] >= state->height) {
            inside = false;
            break;
        }
    }
    if (!inside) {
        piece->x = old_x;
        piece->y = old_y;
        piece->rot = old_rot;
        piece->placed = old_placed;
        if (old_placed) {
            mark_piece(state, piece);
        }
        printf("ERR BOUNDS\n");
        return;
    }
    if (!cells_fit(state, xs, ys, count)) {
        piece->x = old_x;
        piece->y = old_y;
        piece->rot = old_rot;
        piece->placed = old_placed;
        if (old_placed) {
            mark_piece(state, piece);
        }
        printf("ERR OVERLAP\n");
        return;
    }
    piece->x = x;
    piece->y = y;
    piece->rot = rot;
    piece->placed = true;
    record_action(state, ACTION_PLACE, &before);
    mark_piece(state, piece);
    printf("OK PLACE %s %d %d %d %d\n", id, x, y, rot, count);
}

void cmd_remove(AppState *state, const char *id) {
    if (!state->initialized) {
        printf("ERR STATE\n");
        return;
    }
    int index = find_index(state, id);
    if (index < 0) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    Piece before = state->pieces[index];
    clear_piece(state, &before);
    record_action(state, ACTION_REMOVE, &before);
    for (int i = index; i + 1 < state->piece_count; i++) {
        state->pieces[i] = state->pieces[i + 1];
    }
    state->piece_count--;
    printf("OK REMOVE %s\n", id);
}
