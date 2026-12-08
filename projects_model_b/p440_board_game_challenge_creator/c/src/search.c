#include "common.h"

static const char *const FILTER_KEYS[] = {"field", "op", "value", "board", "sort", "limit"};
static const char *const FILTER_FIELDS[] = {"players", "difficulty", "resources",
                                            "missions", "targets", "score"};
static const char *const PREDICATES[] = {"lt", "lte", "gt", "gte", "eq"};
static const char *const SORT_FIELDS[] = {"id", "players", "difficulty", "resources",
                                          "missions", "targets", "score"};
static const char *const LEADER_KEYS[] = {"k", "board"};

static const char *g_sort_field = "score";

static int64_t field_value(const Challenge *challenge, const char *field) {
    if (strcmp(field, "score") == 0) {
        return met_score(challenge);
    }
    if (strcmp(field, "missions") == 0) {
        return dom_mission_count(challenge);
    }
    if (strcmp(field, "targets") == 0) {
        return dom_targets(challenge);
    }
    if (strcmp(field, "players") == 0) {
        return challenge->players;
    }
    if (strcmp(field, "difficulty") == 0) {
        return challenge->difficulty;
    }
    if (strcmp(field, "resources") == 0) {
        return challenge->resources;
    }
    return 0;
}

static bool passes(int64_t actual, const char *op, int64_t expected) {
    if (strcmp(op, "lt") == 0) {
        return actual < expected;
    }
    if (strcmp(op, "lte") == 0) {
        return actual <= expected;
    }
    if (strcmp(op, "gt") == 0) {
        return actual > expected;
    }
    if (strcmp(op, "gte") == 0) {
        return actual >= expected;
    }
    return actual == expected;
}

static int compare_filter(const void *lhs, const void *rhs) {
    const Challenge *left = *(Challenge *const *)lhs;
    const Challenge *right = *(Challenge *const *)rhs;
    if (strcmp(g_sort_field, "id") == 0) {
        return strcmp(left->cid, right->cid);
    }
    int64_t a = field_value(left, g_sort_field);
    int64_t b = field_value(right, g_sort_field);
    if (a != b) {
        return a > b ? -1 : 1;
    }
    return strcmp(left->cid, right->cid);
}

static int compare_rank(const void *lhs, const void *rhs) {
    const Challenge *left = *(Challenge *const *)lhs;
    const Challenge *right = *(Challenge *const *)rhs;
    int64_t a = met_score(left);
    int64_t b = met_score(right);
    if (a != b) {
        return a > b ? -1 : 1;
    }
    int left_missions = dom_mission_count(left);
    int right_missions = dom_mission_count(right);
    if (left_missions != right_missions) {
        return left_missions > right_missions ? -1 : 1;
    }
    int64_t left_targets = dom_targets(left);
    int64_t right_targets = dom_targets(right);
    if (left_targets != right_targets) {
        return left_targets > right_targets ? -1 : 1;
    }
    return strcmp(left->cid, right->cid);
}

void srch_filter(Registry *registry, const Line *line, LineBuf *out) {
    StatusCode code = ST_OK;
    if (!lex_no_extra(line, FILTER_KEYS, 6) || lex_value(line, "field") == NULL ||
        lex_value(line, "op") == NULL || lex_value(line, "value") == NULL) {
        lb_printf(out, "ERR %s", status_text(ST_BAD_ARG));
        return;
    }
    char field[16];
    if (!lex_word_field(line, "field", FILTER_FIELDS, 6, field, sizeof(field),
                        &code, true)) {
        lb_printf(out, "ERR %s", status_text(code));
        return;
    }
    char op[8];
    if (!lex_word_field(line, "op", PREDICATES, 5, op, sizeof(op), &code, true)) {
        lb_printf(out, "ERR %s", status_text(code));
        return;
    }
    int64_t wanted = 0;
    if (!lex_int_field(line, "value", -100000, 100000, &wanted, &code, true)) {
        lb_printf(out, "ERR %s", status_text(code));
        return;
    }
    char board[8] = "";
    bool has_board = lex_value(line, "board") != NULL;
    if (has_board && !lex_word_field(line, "board", BOARDS, BOARD_COUNT, board,
                                     sizeof(board), &code, false)) {
        lb_printf(out, "ERR %s", status_text(code));
        return;
    }
    char order[16];
    snprintf(order, sizeof(order), "score");
    bool has_order = lex_value(line, "sort") != NULL;
    if (has_order && !lex_word_field(line, "sort", SORT_FIELDS, 7, order,
                                     sizeof(order), &code, false)) {
        lb_printf(out, "ERR %s", status_text(code));
        return;
    }
    int64_t limit = 10;
    bool has_limit = lex_value(line, "limit") != NULL;
    if (has_limit && !lex_int_field(line, "limit", 1, 50, &limit, &code, false)) {
        lb_printf(out, "ERR %s", status_text(code));
        return;
    }
    Challenge **rows = NULL;
    if (registry->count > 0) {
        rows = malloc(sizeof(Challenge *) * (size_t)registry->count);
    }
    int taken = 0;
    for (int i = 0; i < registry->count; ++i) {
        Challenge *challenge = &registry->items[i];
        if (has_board && strcmp(challenge->board, board) != 0) {
            continue;
        }
        if (passes(field_value(challenge, field), op, wanted)) {
            rows[taken] = challenge;
            taken += 1;
        }
    }
    g_sort_field = order;
    qsort(rows, (size_t)taken, sizeof(Challenge *), compare_filter);
    if ((int64_t)taken > limit) {
        taken = (int)limit;
    }
    lb_printf(out, "OK FILTER count=%d", taken);
    for (int i = 0; i < taken; ++i) {
        char rendered[LINE_TEXT];
        met_render_row(rows[i], met_score(rows[i]), rendered, sizeof(rendered));
        lb_push(out, rendered);
    }
    free(rows);
}

void srch_leaderboard(Registry *registry, const Line *line, LineBuf *out) {
    StatusCode code = ST_OK;
    if (!lex_no_extra(line, LEADER_KEYS, 2)) {
        lb_printf(out, "ERR %s", status_text(ST_BAD_ARG));
        return;
    }
    int64_t wanted = 0;
    if (!lex_int_field(line, "k", 1, 10, &wanted, &code, true)) {
        lb_printf(out, "ERR %s", status_text(code));
        return;
    }
    char board[8] = "";
    bool has_board = lex_value(line, "board") != NULL;
    if (has_board && !lex_word_field(line, "board", BOARDS, BOARD_COUNT, board,
                                     sizeof(board), &code, false)) {
        lb_printf(out, "ERR %s", status_text(code));
        return;
    }
    Challenge **eligible = NULL;
    if (registry->count > 0) {
        eligible = malloc(sizeof(Challenge *) * (size_t)registry->count);
    }
    int taken = 0;
    for (int i = 0; i < registry->count; ++i) {
        Challenge *challenge = &registry->items[i];
        if (has_board && strcmp(challenge->board, board) != 0) {
            continue;
        }
        eligible[taken] = challenge;
        taken += 1;
    }
    qsort(eligible, (size_t)taken, sizeof(Challenge *), compare_rank);
    if ((int64_t)taken > wanted) {
        taken = (int)wanted;
    }
    int64_t scores[10];
    lb_printf(out, "OK LEADERBOARD count=%d", taken);
    for (int i = 0; i < taken; ++i) {
        scores[i] = met_score(eligible[i]);
        lb_printf(out, "RANK %d id=%s score=%" PRId64 " tier=%s", i + 1,
                  eligible[i]->cid, scores[i], met_tier(scores[i]));
    }
    char summary[LINE_TEXT];
    met_render_summary(scores, taken, summary, sizeof(summary));
    lb_push(out, summary);
    free(eligible);
}
