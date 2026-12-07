#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

static int cmp_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void cmd_eval(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    (void)tokens;
    int total = 0;
    int placed = 0;
    int correct = 0;
    int best = 0;
    if (argc != 1) {
        fail("ARGS");
        return;
    }
    if (!store->initialized) {
        fail("NO_BOARD");
        return;
    }
    for (int index = 0; index < store->piece_count; index += 1) {
        Piece *piece = &store->pieces[index];
        int fit;
        if (piece->pr < 0) {
            continue;
        }
        fit = compute_fit(store, piece);
        total += fit;
        placed += 1;
        if (fit > best) {
            best = fit;
        }
        if (piece->pr == piece->trow && piece->pc == piece->tcol &&
            piece->rot == piece->base) {
            correct += 1;
        }
    }
    printf("EVAL %d %d %d %d\n", total, placed, correct, best);
}

void cmd_stats(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    (void)tokens;
    int fits[MAX_PIECES];
    int fit_count = 0;
    int correct = 0;
    int rot_counts[4] = {0, 0, 0, 0};
    int placed;
    int avg = 0;
    int median = 0;
    int best = 0;
    int worst = 0;
    int pairs = 0;
    int same = 0;
    int near = 0;
    int drs[2] = {1, 0};
    int dcs[2] = {0, 1};
    if (argc != 1) {
        fail("ARGS");
        return;
    }
    if (!store->initialized) {
        fail("NO_BOARD");
        return;
    }
    for (int index = 0; index < store->piece_count; index += 1) {
        Piece *piece = &store->pieces[index];
        rot_counts[piece->rot] += 1;
        if (piece->pr < 0) {
            continue;
        }
        fits[fit_count] = compute_fit(store, piece);
        fit_count += 1;
        if (piece->pr == piece->trow && piece->pc == piece->tcol &&
            piece->rot == piece->base) {
            correct += 1;
        }
    }
    qsort(fits, fit_count, sizeof(int), cmp_int);
    placed = fit_count;
    if (placed > 0) {
        int total = 0;
        for (int index = 0; index < placed; index += 1) {
            total += fits[index];
        }
        avg = total / placed;
        median = fits[(placed - 1) / 2];
        best = fits[placed - 1];
        worst = fits[0];
    }
    for (int index = 0; index < store->piece_count; index += 1) {
        Piece *piece = &store->pieces[index];
        if (piece->pr < 0) {
            continue;
        }
        for (int dir = 0; dir < 2; dir += 1) {
            const char *owner = store_occupant(store, piece->pr + drs[dir],
                                               piece->pc + dcs[dir]);
            int other;
            int diff;
            if (owner[0] == '\0' || strcmp(owner, piece->pid) == 0) {
                continue;
            }
            other = store_find(store, owner);
            if (other < 0) {
                continue;
            }
            pairs += 1;
            diff = abs(piece->tone - store->pieces[other].tone);
            if (diff == 0) {
                same += 1;
            } else if (diff <= 5) {
                near += 1;
            }
        }
    }
    printf("STATS pieces=%d placed=%d correct=%d avg=%d median=%d best=%d worst=%d\n",
           store->piece_count, placed, correct, avg, median, best, worst);
    printf("EDGES pairs=%d same=%d near=%d\n", pairs, same, near);
    printf("ROT %d %d %d %d\n", rot_counts[0], rot_counts[1], rot_counts[2], rot_counts[3]);
    printf("END\n");
}
