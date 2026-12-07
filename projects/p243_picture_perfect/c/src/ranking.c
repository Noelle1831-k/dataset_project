#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

typedef struct {
    int fit;
    char pid[ID_LEN];
} RankRow;

static int cmp_rank(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->fit != b->fit) {
        return a->fit > b->fit ? -1 : 1;
    }
    return strcmp(a->pid, b->pid);
}

int compute_fit(const Store *store, const Piece *piece) {
    int dist;
    int pos;
    int fit;
    int drs[4] = {-1, 1, 0, 0};
    int dcs[4] = {0, 0, -1, 1};
    if (piece->pr < 0) {
        return 0;
    }
    dist = abs(piece->pr - piece->trow) + abs(piece->pc - piece->tcol);
    pos = 40 - 8 * dist;
    if (pos < 0) {
        pos = 0;
    }
    fit = pos;
    if (piece->rot == piece->base) {
        fit += 20;
    }
    for (int index = 0; index < 4; index += 1) {
        int nr = piece->pr + drs[index];
        int nc = piece->pc + dcs[index];
        const char *owner;
        int other;
        int diff;
        if (!store_in_bounds(store, nr, nc)) {
            continue;
        }
        owner = store_occupant(store, nr, nc);
        if (owner[0] == '\0' || strcmp(owner, piece->pid) == 0) {
            continue;
        }
        other = store_find(store, owner);
        if (other < 0) {
            continue;
        }
        diff = abs(piece->tone - store->pieces[other].tone);
        if (diff == 0) {
            fit += 10;
        } else if (diff <= 5) {
            fit += 4;
        }
    }
    return fit;
}

void cmd_fit(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    int index;
    if (argc != 2) {
        fail("ARGS");
        return;
    }
    if (!store->initialized) {
        fail("NO_BOARD");
        return;
    }
    index = store_find(store, tokens[1]);
    if (index < 0) {
        fail("NO_PIECE");
        return;
    }
    printf("FIT %s %d\n", tokens[1], compute_fit(store, &store->pieces[index]));
}

void cmd_rank(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    long limit = 0;
    int take;
    RankRow rows[MAX_PIECES];
    int row_count = 0;
    if (argc != 2) {
        fail("ARGS");
        return;
    }
    if (!store->initialized) {
        fail("NO_BOARD");
        return;
    }
    if (!parse_int(tokens[1], &limit)) {
        fail("ARGS");
        return;
    }
    if (limit < 1) {
        fail("RANGE");
        return;
    }
    for (int index = 0; index < store->piece_count; index += 1) {
        Piece *piece = &store->pieces[index];
        rows[row_count].fit = compute_fit(store, piece);
        snprintf(rows[row_count].pid, ID_LEN, "%s", piece->pid);
        row_count += 1;
    }
    qsort(rows, row_count, sizeof(RankRow), cmp_rank);
    take = row_count;
    if (limit < take) {
        take = (int)limit;
    }
    for (int index = 0; index < take; index += 1) {
        printf("RANK %d %s %d\n", index + 1, rows[index].pid, rows[index].fit);
    }
    printf("END %d\n", take);
}
