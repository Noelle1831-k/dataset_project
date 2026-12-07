#include "app.h"

static bool comes_before(const AppState *state, int left, int right) {
    const Piece *a = &state->pieces[left];
    const Piece *b = &state->pieces[right];
    int ac = cell_count(a);
    int bc = cell_count(b);
    if (ac != bc) {
        return ac > bc;
    }
    return strcmp(a->id, b->id) < 0;
}

int top_placed(const AppState *state, int indices[]) {
    int count = 0;
    for (int i = 0; i < state->piece_count; i++) {
        if (state->pieces[i].placed) {
            indices[count] = i;
            count++;
        }
    }
    for (int i = 1; i < count; i++) {
        int key = indices[i];
        int j = i - 1;
        while (j >= 0 && comes_before(state, key, indices[j])) {
            indices[j + 1] = indices[j];
            j--;
        }
        indices[j + 1] = key;
    }
    return count;
}

static bool better_hint(const Hint *best, int count, const Piece *piece,
                        int x, int y, int rot) {
    if (!best->found) {
        return true;
    }
    if (count != best->count) {
        return count > best->count;
    }
    int compare = strcmp(piece->id, best->piece.id);
    if (compare != 0) {
        return compare < 0;
    }
    if (x != best->x) {
        return x < best->x;
    }
    if (y != best->y) {
        return y < best->y;
    }
    return rot < best->rot;
}

Hint find_hint(const AppState *state) {
    Hint best;
    memset(&best, 0, sizeof(best));
    int free_cells = 0;
    for (int i = 0; i < state->width * state->height; i++) {
        if (state->board[i] == 0) {
            free_cells++;
        }
    }
    for (int index = 0; index < state->piece_count; index++) {
        const Piece *piece = &state->pieces[index];
        if (piece->placed) {
            continue;
        }
        int count = cell_count(piece);
        if (count > free_cells) {
            continue;
        }
        if (best.found) {
            if (count < best.count) {
                continue;
            }
            if (count == best.count && strcmp(piece->id, best.piece.id) > 0) {
                continue;
            }
        }
        int xs[MAX_CELLS];
        int ys[MAX_CELLS];
        for (int x = 0; x < state->width; x++) {
            for (int y = 0; y < state->height; y++) {
                for (int rot = 0; rot < 4; rot++) {
                    int cell_total = piece_cells(piece, x, y, rot, xs, ys);
                    if (!cells_fit(state, xs, ys, cell_total)) {
                        continue;
                    }
                    if (better_hint(&best, count, piece, x, y, rot)) {
                        best.found = true;
                        best.piece = *piece;
                        best.x = x;
                        best.y = y;
                        best.rot = rot;
                        best.count = count;
                    }
                }
            }
        }
    }
    return best;
}
