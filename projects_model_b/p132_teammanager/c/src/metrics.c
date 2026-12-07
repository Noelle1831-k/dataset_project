#include "common.h"

static int met_compare_int(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_summary(const Registry *registry, Summary *summary) {
    memset(summary, 0, sizeof(*summary));
    if (registry->count == 0) {
        return;
    }
    int64_t total_rating = 0;
    int64_t total_form = 0;
    int64_t total_wage = 0;
    int64_t ratings[TM_MAX_PLAYERS];
    for (int index = 0; index < registry->count; ++index) {
        const Player *player = &registry->players[index];
        total_rating += player->rating;
        total_form += player->form;
        total_wage += player->wage;
        ratings[index] = player->rating;
    }
    qsort(ratings, (size_t)registry->count, sizeof(int64_t), met_compare_int);
    const int64_t count = registry->count;
    const int64_t middle = count / 2;
    summary->count = count;
    summary->wage = total_wage;
    summary->avg_rating = total_rating / count;
    summary->median_rating = count % 2 == 1
        ? ratings[middle] : (ratings[middle - 1] + ratings[middle]) / 2;
    summary->max_rating = ratings[count - 1];
    summary->min_rating = ratings[0];
    summary->avg_form = total_form / count;
}

static StatusCode met_summary_report(const GameState *state,
                                     const Command *command, Output *output) {
    static const char *const allowed[] = {"scope"};
    if (!lex_only(command, allowed, 1)) {
        return ST_BAD_ARG;
    }
    Summary summary;
    met_summary(&state->registry, &summary);
    char line[TM_MAX_OUT_TEXT];
    snprintf(line, sizeof(line),
             "OK REPORT scope=summary players=%" PRId64 " wage=%" PRId64
             " avg_rating=%" PRId64 " median_rating=%" PRId64
             " max_rating=%" PRId64 " min_rating=%" PRId64
             " avg_form=%" PRId64 " points=%" PRId64 " tick=%" PRId64
             " wins=%" PRId64 " draws=%" PRId64 " losses=%" PRId64
             " budget=%" PRId64,
             summary.count, summary.wage, summary.avg_rating,
             summary.median_rating, summary.max_rating, summary.min_rating,
             summary.avg_form, state->points, state->tick, state->wins,
             state->draws, state->losses, state->budget);
    io_add(output, line);
    return ST_OK;
}

static StatusCode met_squad_report(const GameState *state,
                                   const Command *command, Output *output) {
    static const char *const allowed[] = {
        "scope", "role", "min_rating", "sort", "order", "limit"
    };
    static const char *const roles[] = {"GK", "DEF", "MID", "FWD"};
    if (!lex_only(command, allowed, 6)) {
        return ST_BAD_ARG;
    }
    char role[TM_ROLE_CAP] = "";
    const char *role_text = cmd_get(command, "role");
    if (role_text != NULL &&
        !dom_choice(role_text, roles, 4, role, sizeof(role))) {
        return ST_BAD_ARG;
    }
    int64_t minimum = 0;
    const char *min_text = cmd_get(command, "min_rating");
    if (min_text != NULL &&
        (!lex_int(min_text, &minimum) || !dom_in_range(minimum, 0, 100))) {
        return ST_BAD_ARG;
    }
    char field[16];
    const char *sort_text = cmd_get(command, "sort");
    strncpy(field, sort_text == NULL ? "id" : sort_text, sizeof(field) - 1);
    field[sizeof(field) - 1] = '\0';
    lex_lower(field);
    if (strcmp(field, "id") != 0 && strcmp(field, "rating") != 0 &&
        strcmp(field, "wage") != 0 && strcmp(field, "form") != 0) {
        return ST_BAD_ARG;
    }
    char order[8];
    const char *order_text = cmd_get(command, "order");
    strncpy(order, order_text == NULL ? "asc" : order_text, sizeof(order) - 1);
    order[sizeof(order) - 1] = '\0';
    lex_lower(order);
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        return ST_BAD_ARG;
    }
    int64_t limit = 0;
    const char *limit_text = cmd_get(command, "limit");
    if (!lex_int(limit_text == NULL ? "50" : limit_text, &limit) ||
        !dom_in_range(limit, 1, 50)) {
        return ST_BAD_ARG;
    }
    Player selected[TM_MAX_PLAYERS];
    int count = 0;
    srch_filter(&state->registry, role, minimum, selected, &count);
    srch_sort(selected, count, field, order);
    if (count > limit) {
        count = (int)limit;
    }
    char line[TM_MAX_OUT_TEXT];
    snprintf(line, sizeof(line), "OK REPORT scope=squad count=%d", count);
    io_add(output, line);
    for (int index = 0; index < count; ++index) {
        snprintf(line, sizeof(line),
                 "PLAYER id=%s role=%s rating=%" PRId64 " form=%" PRId64
                 " wage=%" PRId64,
                 selected[index].id, selected[index].role,
                 selected[index].rating, selected[index].form,
                 selected[index].wage);
        io_add(output, line);
    }
    return ST_OK;
}

static StatusCode met_leaders_report(const GameState *state,
                                     const Command *command, Output *output) {
    static const char *const allowed[] = {"scope", "limit"};
    if (!lex_only(command, allowed, 2)) {
        return ST_BAD_ARG;
    }
    int64_t limit = 0;
    const char *limit_text = cmd_get(command, "limit");
    if (!lex_int(limit_text == NULL ? "3" : limit_text, &limit) ||
        !dom_in_range(limit, 1, 20)) {
        return ST_BAD_ARG;
    }
    if (state->registry.count == 0) {
        return ST_EMPTY;
    }
    Player chosen[TM_MAX_PLAYERS];
    int count = 0;
    srch_top(state->registry.players, state->registry.count, limit,
             chosen, &count);
    char line[TM_MAX_OUT_TEXT];
    snprintf(line, sizeof(line), "OK REPORT scope=leaders count=%d", count);
    io_add(output, line);
    for (int index = 0; index < count; ++index) {
        snprintf(line, sizeof(line),
                 "RANK rank=%d id=%s rating=%" PRId64 " form=%" PRId64,
                 index + 1, chosen[index].id, chosen[index].rating,
                 chosen[index].form);
        io_add(output, line);
    }
    return ST_OK;
}

StatusCode met_report(const GameState *state, const Command *command,
                      Output *output) {
    static const char *const required[] = {"scope"};
    if (!lex_require(command, required, 1)) {
        return ST_BAD_ARG;
    }
    char scope[16];
    strncpy(scope, cmd_get(command, "scope"), sizeof(scope) - 1);
    scope[sizeof(scope) - 1] = '\0';
    lex_upper(scope);
    if (strcmp(scope, "SUMMARY") == 0) {
        return met_summary_report(state, command, output);
    }
    if (strcmp(scope, "SQUAD") == 0) {
        return met_squad_report(state, command, output);
    }
    if (strcmp(scope, "LEADERS") == 0) {
        return met_leaders_report(state, command, output);
    }
    return ST_BAD_ARG;
}
