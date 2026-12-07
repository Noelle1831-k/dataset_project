#include "common.h"

static int compare_scores(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a > b ? 1 : (a < b ? -1 : 0);
}

void met_render_board(const Board *board, char *buf, size_t size) {
    snprintf(buf, size,
             "BOARD id=%s difficulty=%d pieces=%" PRId64 " placed=%" PRId64
             " moves=%" PRId64 " elapsed=%" PRId64 " hints=%" PRId64
             " status=%s score=%" PRId64 " progress_bp=%" PRId64,
             board->id, board->difficulty, board->pieces, board->placed,
             board->moves, board->elapsed, board->hints, dom_status(board),
             dom_score(board), dom_progress(board));
}

void met_error(StatusCode code) {
    printf("ERR %s\n", lex_status_name(code));
}

static int64_t median_score(int count, int64_t *scores) {
    int64_t sum;
    if (count == 0) {
        return 0;
    }
    qsort(scores, (size_t)count, sizeof(int64_t), compare_scores);
    if (count % 2 == 1) {
        return scores[count / 2];
    }
    sum = scores[count / 2 - 1] + scores[count / 2];
    return sum / 2;
}

void met_filter(Board *boards[], int count) {
    int i;
    int complete = 0;
    int64_t progress_sum = 0;
    int64_t scores[MAX_BOARDS];
    char line[512];
    if (count == 0) {
        printf("EMPTY\n");
        return;
    }
    for (i = 0; i < count; i++) {
        met_render_board(boards[i], line, sizeof(line));
        printf("%s\n", line);
        progress_sum += dom_progress(boards[i]);
        if (dom_is_complete(boards[i])) { scores[complete++] = dom_score(boards[i]); }
    }
    printf("TOTAL count=%d complete=%d avg_progress_bp=%" PRId64
           " median_score=%" PRId64 "\n", count, complete,
           progress_sum / count, median_score(complete, scores));
}

void met_leaderboard(Board *boards[], int count) {
    int i;
    if (count == 0) {
        printf("EMPTY\n");
        return;
    }
    for (i = 0; i < count; i++) {
        printf("RANK pos=%d id=%s score=%" PRId64 " elapsed=%" PRId64
               " moves=%" PRId64 "\n", i + 1, boards[i]->id,
               dom_score(boards[i]), boards[i]->elapsed, boards[i]->moves);
    }
}
