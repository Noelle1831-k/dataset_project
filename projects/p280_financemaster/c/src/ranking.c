#include "app.h"

ll dept_score(ll level, ll invested) {
    ll bonus = invested / 1000;
    if (bonus > 99999) {
        bonus = 99999;
    }
    return level * 100000 + bonus;
}

static int row_before(const RankRow *left, const RankRow *right) {
    if (left->level != right->level) {
        return left->level > right->level;
    }
    if (left->invested != right->invested) {
        return left->invested > right->invested;
    }
    return strcmp(left->name, right->name) < 0;
}

void rank_rows(const State *state, RankRow rows[DEPT_COUNT]) {
    int code = 0;
    while (code < DEPT_COUNT) {
        rows[code].name = dept_name(code);
        rows[code].level = state->levels[code];
        rows[code].invested = state->dept_invest[code];
        rows[code].score = dept_score(rows[code].level, rows[code].invested);
        code += 1;
    }
    int index = 1;
    while (index < DEPT_COUNT) {
        RankRow key = rows[index];
        int scan = index - 1;
        while (scan >= 0 && !row_before(&rows[scan], &key)) {
            rows[scan + 1] = rows[scan];
            scan -= 1;
        }
        rows[scan + 1] = key;
        index += 1;
    }
}

void rank_lines(const State *state, Lines *out) {
    lines_reset(out);
    RankRow rows[DEPT_COUNT];
    rank_rows(state, rows);
    int index = 0;
    while (index < DEPT_COUNT) {
        snprintf(out->lines[out->count], LINE_LEN, "RANK %d %s %lld %lld %lld",
                 index + 1, rows[index].name, rows[index].level,
                 rows[index].invested, rows[index].score);
        out->count += 1;
        index += 1;
    }
}
