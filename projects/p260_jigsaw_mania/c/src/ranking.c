#include "app.h"

typedef struct {
    int key[3];
    int pid;
} KeyedPiece;

typedef struct {
    int rot;
    int pid;
} RotPair;

static int cmp_desc(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a > b) {
        return -1;
    }
    if (a < b) {
        return 1;
    }
    return 0;
}

static int cmp_keyed(const void *left, const void *right) {
    const KeyedPiece *a = (const KeyedPiece *)left;
    const KeyedPiece *b = (const KeyedPiece *)right;
    for (int i = 0; i < 3; i += 1) {
        if (a->key[i] != b->key[i]) {
            return a->key[i] < b->key[i] ? -1 : 1;
        }
    }
    return 0;
}

static int cmp_rot(const void *left, const void *right) {
    const RotPair *a = (const RotPair *)left;
    const RotPair *b = (const RotPair *)right;
    if (a->rot != b->rot) {
        return a->rot < b->rot ? -1 : 1;
    }
    if (a->pid != b->pid) {
        return a->pid < b->pid ? -1 : 1;
    }
    return 0;
}

int correct_ids(const Board *board, int *out, int cap) {
    int count = 0;
    for (int i = 0; i < board->total; i += 1) {
        const Piece *piece = &board->pieces[i];
        if (piece->placed < 0 || piece->rot != 0) {
            continue;
        }
        if (count >= cap) {
            break;
        }
        out[count] = piece->pid;
        count += 1;
    }
    return count;
}

int rank_desc(const int *ids, int count, int *out, int cap, int limit) {
    int buffer[BOARD_MAX_PIECES];
    int kept = 0;
    int usable = count < BOARD_MAX_PIECES ? count : BOARD_MAX_PIECES;
    for (int i = 0; i < usable; i += 1) {
        buffer[i] = ids[i];
    }
    qsort(buffer, (size_t)usable, sizeof(int), cmp_desc);
    if (limit <= 0) {
        return 0;
    }
    for (int i = 0; i < usable; i += 1) {
        if (kept >= limit || kept >= cap) {
            break;
        }
        out[kept] = buffer[i];
        kept += 1;
    }
    return kept;
}

int best_id(const Board *board) {
    int best = 0;
    for (int i = 0; i < board->total; i += 1) {
        const Piece *piece = &board->pieces[i];
        if (piece->placed < 0 || piece->rot != 0) {
            continue;
        }
        if (piece->pid > best) {
            best = piece->pid;
        }
    }
    return best;
}

void rank_key(const Piece *piece, int home_index, int key[3]) {
    int diff = 0;
    key[0] = (piece->placed >= 0 && piece->rot == 0) ? 0 : 1;
    if (piece->placed < 0) {
        key[1] = 1 << 20;
    } else {
        diff = piece->placed - home_index;
        if (diff < 0) {
            diff = -diff;
        }
        key[1] = diff;
    }
    key[2] = piece->pid;
}

int ordered_pieces(const Board *board, int *out, int cap) {
    KeyedPiece scored[BOARD_MAX_PIECES];
    int count = 0;
    for (int i = 0; i < board->total; i += 1) {
        const Piece *piece = &board->pieces[i];
        int home = piece->home_r * board->cols + piece->home_c;
        rank_key(piece, home, scored[i].key);
        scored[i].pid = piece->pid;
        count += 1;
    }
    qsort(scored, (size_t)count, sizeof(KeyedPiece), cmp_keyed);
    for (int i = 0; i < count; i += 1) {
        if (i >= cap) {
            break;
        }
        out[i] = scored[i].pid;
    }
    return count < cap ? count : cap;
}

int top_k_rotation(const Board *board, int *out, int cap, int limit) {
    RotPair pairs[BOARD_MAX_PIECES];
    int count = 0;
    int kept = 0;
    for (int i = 0; i < board->total; i += 1) {
        const Piece *piece = &board->pieces[i];
        if (piece->placed < 0) {
            continue;
        }
        pairs[count].rot = piece->rot;
        pairs[count].pid = piece->pid;
        count += 1;
    }
    qsort(pairs, (size_t)count, sizeof(RotPair), cmp_rot);
    for (int i = 0; i < count; i += 1) {
        if (kept >= limit || kept >= cap) {
            break;
        }
        out[kept] = pairs[i].pid;
        kept += 1;
    }
    return kept;
}
