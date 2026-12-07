#include "common.h"

static int cmp_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a == b) return 0;
    return a < b ? -1 : 1;
}

void met_stats(const int *values, int n, Stats *out) {
    out->mean = 0;
    out->median = 0;
    out->p90 = 0;
    out->max = 0;
    out->outliers = 0;
    if (n <= 0) return;
    int ordered[JRN_MAX];
    int count = n > JRN_MAX ? JRN_MAX : n;
    for (int i = 0; i < count; ++i) ordered[i] = values[i];
    qsort(ordered, (size_t)count, sizeof(int), cmp_int);
    int total = 0;
    for (int i = 0; i < count; ++i) total += ordered[i];
    out->mean = total / count;
    out->median = ordered[(count - 1) / 2];
    int index = (9 * count + 9) / 10 - 1;
    if (index >= count) index = count - 1;
    out->p90 = ordered[index];
    out->max = ordered[count - 1];
    for (int i = 0; i < count; ++i) {
        if (ordered[i] * 2 < out->mean || ordered[i] > out->mean * 2) {
            out->outliers += 1;
        }
    }
}

int met_score(const Board *board, const Journal *journal) {
    int points = jrn_total(journal);
    if (strcmp(board->status, "ESCAPED") == 0) points += 100;
    points -= dom_distance(board) * 2;
    points -= board->undos * 3;
    return points < 0 ? 0 : points;
}

const char *met_grade(int score) {
    if (score >= 160) return "S";
    if (score >= 110) return "A";
    if (score >= 60) return "B";
    return "C";
}

void met_state_header(const Board *board, int blocks, char *out, size_t cap) {
    snprintf(out, cap,
             "STATE w=%d h=%d player=%d,%d exit=%d,%d status=%s moves=%d "
             "pushes=%d blocks=%d distance=%d",
             board->width, board->height, board->player.row, board->player.col,
             board->exit_pos.row, board->exit_pos.col, board->status, board->moves,
             board->pushes, blocks, dom_distance(board));
}

void met_print_report(const Board *board, const Journal *journal, int blocks) {
    int values[JRN_MAX];
    int count = jrn_values(journal, values, JRN_MAX);
    Stats stats;
    met_stats(values, count, &stats);
    int score = met_score(board, journal);
    printf("REPORT moves=%d pushes=%d undos=%d shifts=%d blocks=%d distance=%d "
           "score=%d mean=%d median=%d p90=%d max=%d outliers=%d status=%s\n",
           board->moves, board->pushes, board->undos, board->shifts, blocks,
           dom_distance(board), score, stats.mean, stats.median, stats.p90,
           stats.max, stats.outliers, board->status);
    printf("GRADE %s\n", met_grade(score));
}
