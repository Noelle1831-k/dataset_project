#include "app.h"

static int compare_int(const void *left, const void *right) {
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

static int median_of(int *values, int n) {
    if (n == 0) {
        return 0;
    }
    qsort(values, (size_t)n, sizeof(int), compare_int);
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return (values[n / 2 - 1] + values[n / 2]) / 2;
}

void cmd_stats(State *st, char *toks[], int n, char *out, size_t cap) {
    if (!st->ready) {
        out_line(out, cap, "ERR E_STATE");
        return;
    }
    if (n != 1) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    int count = st->nrolls;
    int dice_total = 0;
    int sum_total = 0;
    int sum_score = 0;
    for (int i = 0; i < count; i += 1) {
        dice_total += st->rolls[i].ndice;
        sum_total += st->rolls[i].total;
        sum_score += st->rolls[i].score;
    }
    int mean = (count > 0) ? sum_total / count : 0;
    int totals[MAX_ROLLS];
    for (int i = 0; i < count; i += 1) {
        totals[i] = st->rolls[i].total;
    }
    int med = median_of(totals, count);
    int best_id = 0;
    int max_total = 0;
    if (count > 0) {
        int at = 0;
        for (int i = 1; i < count; i += 1) {
            if (better(&st->rolls[i], &st->rolls[at])) {
                at = i;
            }
        }
        best_id = st->rolls[at].id;
        max_total = st->rolls[at].total;
    }
    int min_total = 0;
    if (count > 0) {
        min_total = st->rolls[0].total;
        for (int i = 0; i < count; i += 1) {
            if (st->rolls[i].total < min_total) {
                min_total = st->rolls[i].total;
            }
        }
    }
    out_line(out, cap,
             "STATS rolls=%d dice=%d sum=%d mean=%d median=%d max=%d min=%d "
             "score=%d best=%d undos=%d dice_count=%d sides=%d next=%d",
             count, dice_total, sum_total, mean, med, max_total, min_total,
             sum_score, best_id, st->undos, st->dice, st->sides, st->next_id);
}
