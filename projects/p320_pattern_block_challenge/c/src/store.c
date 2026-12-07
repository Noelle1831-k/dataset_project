#include "app.h"

typedef struct {
    const char *name;
    int count;
    int xs[4];
    int ys[4];
} ShapeDef;

static const ShapeDef SHAPES[5] = {
    {"SQ", 4, {0, 1, 0, 1}, {0, 0, 1, 1}},
    {"LN", 3, {0, 1, 2, 0}, {0, 0, 0, 0}},
    {"L", 4, {0, 0, 0, 1}, {0, 1, 2, 2}},
    {"T", 4, {0, 1, 2, 1}, {0, 0, 0, 1}},
    {"Z", 4, {0, 1, 1, 2}, {0, 0, 1, 1}}
};

static const ShapeDef *shape_def(const char *shape) {
    for (int i = 0; i < 5; i++) {
        if (strcmp(shape, SHAPES[i].name) == 0) {
            return &SHAPES[i];
        }
    }
    return &SHAPES[0];
}

void make_piece(Piece *piece, const char *id, const char *shape, int size) {
    memset(piece, 0, sizeof(Piece));
    strncpy(piece->id, id, 32);
    piece->id[32] = '\0';
    strncpy(piece->shape, shape, 2);
    piece->shape[2] = '\0';
    piece->size = size;
    piece->x = -1;
    piece->y = -1;
    piece->rot = 0;
    piece->placed = false;
}

int cell_count(const Piece *piece) {
    const ShapeDef *def = shape_def(piece->shape);
    return def->count * piece->size * piece->size;
}

int piece_cells(const Piece *piece, int origin_x, int origin_y, int rot,
                int xs[], int ys[]) {
    const ShapeDef *def = shape_def(piece->shape);
    int base_x[4];
    int base_y[4];
    for (int i = 0; i < def->count; i++) {
        base_x[i] = def->xs[i];
        base_y[i] = def->ys[i];
    }
    for (int turn = 0; turn < rot % 4; turn++) {
        for (int i = 0; i < def->count; i++) {
            int px = base_x[i];
            int py = base_y[i];
            base_x[i] = py;
            base_y[i] = -px;
        }
    }
    int min_x = base_x[0];
    int min_y = base_y[0];
    for (int i = 1; i < def->count; i++) {
        if (base_x[i] < min_x) {
            min_x = base_x[i];
        }
        if (base_y[i] < min_y) {
            min_y = base_y[i];
        }
    }
    int count = 0;
    for (int i = 0; i < def->count; i++) {
        int bx = base_x[i] - min_x;
        int by = base_y[i] - min_y;
        for (int dy = 0; dy < piece->size; dy++) {
            for (int dx = 0; dx < piece->size; dx++) {
                xs[count] = origin_x + bx * piece->size + dx;
                ys[count] = origin_y + by * piece->size + dy;
                count++;
            }
        }
    }
    return count;
}

int find_index(const AppState *state, const char *id) {
    for (int i = 0; i < state->piece_count; i++) {
        if (strcmp(state->pieces[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Piece *find_piece(AppState *state, const char *id) {
    int index = find_index(state, id);
    if (index < 0) {
        return NULL;
    }
    return &state->pieces[index];
}

unsigned char board_get(const AppState *state, int x, int y) {
    return state->board[y * state->width + x];
}

void board_set(AppState *state, int x, int y, unsigned char value) {
    state->board[y * state->width + x] = value;
}

int clear_piece(AppState *state, const Piece *piece) {
    if (!piece->placed) {
        return 0;
    }
    int xs[MAX_CELLS];
    int ys[MAX_CELLS];
    int count = piece_cells(piece, piece->x, piece->y, piece->rot, xs, ys);
    for (int i = 0; i < count; i++) {
        board_set(state, xs[i], ys[i], 0);
    }
    return count;
}

int mark_piece(AppState *state, const Piece *piece) {
    int xs[MAX_CELLS];
    int ys[MAX_CELLS];
    int count = piece_cells(piece, piece->x, piece->y, piece->rot, xs, ys);
    for (int i = 0; i < count; i++) {
        board_set(state, xs[i], ys[i], 1);
    }
    return count;
}

bool cells_fit(const AppState *state, const int xs[], const int ys[], int count) {
    for (int i = 0; i < count; i++) {
        if (xs[i] < 0 || ys[i] < 0 || xs[i] >= state->width ||
            ys[i] >= state->height) {
            return false;
        }
        if (board_get(state, xs[i], ys[i]) != 0) {
            return false;
        }
    }
    return true;
}

void reset_state(AppState *state, int width, int height) {
    state->initialized = true;
    state->width = width;
    state->height = height;
    memset(state->board, 0, sizeof(state->board));
    state->piece_count = 0;
    state->history_count = 0;
}
