#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

static void piece_line(const Piece *piece) {
    printf("PIECE %s %d %d %d %d %d %d %d\n", piece->pid, piece->trow, piece->tcol,
           piece->base, piece->rot, piece->tone, piece->pr, piece->pc);
}

static int cmp_piece_id(const void *left, const void *right) {
    const Piece *a = (const Piece *)left;
    const Piece *b = (const Piece *)right;
    return strcmp(a->pid, b->pid);
}

typedef struct {
    int fit;
    const char *pid;
} FitRow;

static int cmp_fit_row(const void *left, const void *right) {
    const FitRow *a = (const FitRow *)left;
    const FitRow *b = (const FitRow *)right;
    if (a->fit != b->fit) {
        return a->fit > b->fit ? -1 : 1;
    }
    return strcmp(a->pid, b->pid);
}

void cmd_list(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    Piece chosen[MAX_PIECES];
    int chosen_count = 0;
    int mode = 0;
    if (argc != 2) {
        fail("ARGS");
        return;
    }
    if (!store->initialized) {
        fail("NO_BOARD");
        return;
    }
    if (strcmp(tokens[1], "ALL") == 0) {
        mode = 1;
    } else if (strcmp(tokens[1], "PLACED") == 0) {
        mode = 2;
    } else if (strcmp(tokens[1], "UNPLACED") == 0) {
        mode = 3;
    } else {
        fail("MODE");
        return;
    }
    for (int index = 0; index < store->piece_count; index += 1) {
        Piece *piece = &store->pieces[index];
        bool take = false;
        if (mode == 1) {
            take = true;
        } else if (mode == 2) {
            take = piece->pr >= 0;
        } else {
            take = piece->pr < 0;
        }
        if (take) {
            chosen[chosen_count] = *piece;
            chosen_count += 1;
        }
    }
    qsort(chosen, chosen_count, sizeof(Piece), cmp_piece_id);
    for (int index = 0; index < chosen_count; index += 1) {
        piece_line(&chosen[index]);
    }
    printf("END %d\n", chosen_count);
}

static void query_tone(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    long lo = 0;
    long hi = 0;
    Piece chosen[MAX_PIECES];
    int chosen_count = 0;
    if (argc != 4) {
        fail("ARGS");
        return;
    }
    if (!parse_int(tokens[2], &lo) || !parse_int(tokens[3], &hi)) {
        fail("ARGS");
        return;
    }
    if (lo < 0 || lo > 99 || hi < 0 || hi > 99 || lo > hi) {
        fail("RANGE");
        return;
    }
    for (int index = 0; index < store->piece_count; index += 1) {
        Piece *piece = &store->pieces[index];
        if (piece->tone >= lo && piece->tone <= hi) {
            chosen[chosen_count] = *piece;
            chosen_count += 1;
        }
    }
    qsort(chosen, chosen_count, sizeof(Piece), cmp_piece_id);
    for (int index = 0; index < chosen_count; index += 1) {
        piece_line(&chosen[index]);
    }
    printf("END %d\n", chosen_count);
}

static void query_row(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    long row = 0;
    Piece chosen[MAX_PIECES];
    int chosen_count = 0;
    if (argc != 3) {
        fail("ARGS");
        return;
    }
    if (!parse_int(tokens[2], &row)) {
        fail("ARGS");
        return;
    }
    if (row < 0 || row >= store->rows) {
        fail("RANGE");
        return;
    }
    for (int index = 0; index < store->piece_count; index += 1) {
        Piece *piece = &store->pieces[index];
        if (piece->trow == row) {
            chosen[chosen_count] = *piece;
            chosen_count += 1;
        }
    }
    qsort(chosen, chosen_count, sizeof(Piece), cmp_piece_id);
    for (int index = 0; index < chosen_count; index += 1) {
        piece_line(&chosen[index]);
    }
    printf("END %d\n", chosen_count);
}

static void query_fit(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    long minimum = 0;
    FitRow rows[MAX_PIECES];
    int row_count = 0;
    if (argc != 3) {
        fail("ARGS");
        return;
    }
    if (!parse_int(tokens[2], &minimum)) {
        fail("ARGS");
        return;
    }
    for (int index = 0; index < store->piece_count; index += 1) {
        Piece *piece = &store->pieces[index];
        int fit = compute_fit(store, piece);
        if (fit >= minimum) {
            rows[row_count].fit = fit;
            rows[row_count].pid = piece->pid;
            row_count += 1;
        }
    }
    qsort(rows, row_count, sizeof(FitRow), cmp_fit_row);
    for (int index = 0; index < row_count; index += 1) {
        printf("PIECE %s %d\n", rows[index].pid, rows[index].fit);
    }
    printf("END %d\n", row_count);
}

static void query_slot(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    long row = 0;
    long col = 0;
    const char *owner;
    if (argc != 4) {
        fail("ARGS");
        return;
    }
    if (!parse_int(tokens[2], &row) || !parse_int(tokens[3], &col)) {
        fail("ARGS");
        return;
    }
    if (row < 0 || row >= store->rows || col < 0 || col >= store->cols) {
        fail("RANGE");
        return;
    }
    owner = store_occupant(store, (int)row, (int)col);
    if (owner[0] == '\0') {
        printf("SLOT %ld %ld -\n", row, col);
        return;
    }
    printf("SLOT %ld %ld %s\n", row, col, owner);
}

void cmd_query(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    if (argc < 2) {
        fail("ARGS");
        return;
    }
    if (!store->initialized) {
        fail("NO_BOARD");
        return;
    }
    if (strcmp(tokens[1], "TONE") == 0) {
        query_tone(store, argc, tokens);
        return;
    }
    if (strcmp(tokens[1], "ROW") == 0) {
        query_row(store, argc, tokens);
        return;
    }
    if (strcmp(tokens[1], "FIT") == 0) {
        query_fit(store, argc, tokens);
        return;
    }
    if (strcmp(tokens[1], "SLOT") == 0) {
        query_slot(store, argc, tokens);
        return;
    }
    fail("MODE");
}
