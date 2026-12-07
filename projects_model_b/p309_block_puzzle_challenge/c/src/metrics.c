#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

static int64_t mean_value(const int64_t *values, int count) {
    int64_t total = 0;
    int index;
    for (index = 0; index < count; index++) {
        total += values[index];
    }
    return count > 0 ? total / count : 0;
}

StatusCode met_stats(Registry *registry, const Args *args, Lines *lines) {
    static const char *const allowed[] = {"level", "limit"};
    static const char *const statuses[] = {"active", "complete", "stuck", "abandoned"};
    bool has_level = false;
    bool present = false;
    int64_t level = 0;
    int64_t limit = 3;
    Run *runs[MAX_RUNS];
    Run *outliers[MAX_RUNS];
    Run *top[MAX_RUNS];
    int64_t scores[MAX_RUNS];
    int64_t moves = 0;
    int64_t total_lines = 0;
    int64_t average;
    int64_t maximum = 0;
    int count = 0;
    int outlier_count = 0;
    int top_count;
    int counts[4] = {0, 0, 0, 0};
    int index;
    int slot;
    StatusCode status = lex_ensure_keys(args, allowed, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "level", false, 0, 1, 5, &level, &has_level);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(args, "limit", false, 3, 1, 10, &limit, &present);
    if (status != ST_OK) {
        return status;
    }
    for (index = 0; index < registry->count; index++) {
        Run *run = reg_at(registry, index);
        if (has_level && run->level != level) {
            continue;
        }
        runs[count] = run;
        scores[count] = run->score;
        moves += run->moves;
        total_lines += run->lines;
        count++;
    }
    for (slot = 0; slot < 4; slot++) {
        for (index = 0; index < count; index++) {
            if (strcmp(runs[index]->status, statuses[slot]) == 0) {
                counts[slot]++;
            }
        }
    }
    qsort(scores, (size_t)count, sizeof(scores[0]), compare_i64);
    average = mean_value(scores, count);
    if (count > 0) {
        maximum = scores[count - 1];
    }
    int64_t median = 0;
    int64_t p90 = 0;
    if (count > 0) {
        int middle = count / 2;
        if (count % 2 == 1) {
            median = scores[middle];
        } else {
            median = (scores[middle - 1] + scores[middle]) / 2;
        }
        int rank = (9 * count + 9) / 10;
        p90 = scores[rank - 1];
    }
    lines_add(lines, "STATS runs=%d active=%d complete=%d stuck=%d abandoned=%d"
               " moves=%" PRId64 " lines=%" PRId64 " mean=%" PRId64
               " median=%" PRId64 " p90=%" PRId64 " max=%" PRId64,
               count, counts[0], counts[1], counts[2], counts[3],
               moves, total_lines, average, median, p90, maximum);
    for (index = 0; index < count; index++) {
        if (runs[index]->score > average * 2) {
            outliers[outlier_count++] = runs[index];
        }
    }
    for (index = 0; index < outlier_count - 1; index++) {
        int best = index;
        for (slot = index + 1; slot < outlier_count; slot++) {
            if (outliers[slot]->score > outliers[best]->score ||
                (outliers[slot]->score == outliers[best]->score &&
                 outliers[slot]->id < outliers[best]->id)) {
                best = slot;
            }
        }
        if (best != index) {
            Run *swap = outliers[index];
            outliers[index] = outliers[best];
            outliers[best] = swap;
        }
    }
    for (index = 0; index < outlier_count; index++) {
        lines_add(lines, "OUTLIER id=%" PRId64 " score=%" PRId64,
                  outliers[index]->id, outliers[index]->score);
    }
    top_count = srch_leaderboard(registry, has_level, level, (int)limit, top, MAX_RUNS);
    for (index = 0; index < top_count; index++) {
        Run *run = top[index];
        lines_add(lines, "TOP rank=%d id=%" PRId64 " score=%" PRId64
                  " lines=%" PRId64 " level=%" PRId64 " status=%s",
                  index + 1, run->id, run->score, run->lines, run->level, run->status);
    }
    lines_add(lines, "END top=%d", top_count);
    return ST_OK;
}

void met_render_state(const Run *run, Lines *lines) {
    int row;
    int col;
    int filled = 0;
    lines_add(lines, "RUN id=%" PRId64 " level=%" PRId64 " status=%s"
               " score=%" PRId64 " lines=%" PRId64 " moves=%" PRId64
               " target=%" PRId64 " combo=%" PRId64,
               run->id, run->level, run->status, run->score, run->lines,
               run->moves, run->target, run->combo);
    lines_add(lines, "HAND slot0=%c slot1=%c slot2=%c",
              run->hand[0], run->hand[1], run->hand[2]);
    for (row = 0; row < BOARD_SIZE; row++) {
        char data[BOARD_SIZE + 1];
        for (col = 0; col < BOARD_SIZE; col++) {
            if (run->board[row][col] != 0) {
                data[col] = '#';
                filled++;
            } else {
                data[col] = '.';
            }
        }
        data[BOARD_SIZE] = '\0';
        lines_add(lines, "ROW r=%d data=%s", row, data);
    }
    lines_add(lines, "END board=%dx%d filled=%d empty=%d",
              BOARD_SIZE, BOARD_SIZE, filled, BOARD_SIZE * BOARD_SIZE - filled);
}
