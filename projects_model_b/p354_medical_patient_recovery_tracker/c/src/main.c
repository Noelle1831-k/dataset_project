#include "common.h"

static bool line_blank(const char *line) {
    for (size_t i = 0; line[i] != '\0'; ++i) {
        if (!isspace((unsigned char)line[i])) {
            return false;
        }
    }
    return true;
}

static StatusCode handle_register(OperationEngine *engine, const Lexed *lexed,
                                  char *out, size_t cap) {
    static const char *const keys[] = {"id", "name", "plan", "baseline"};
    char id[PID_CAP];
    char name[NAME_CAP];
    char plan[PLAN_CAP];
    int64_t baseline = 0;
    StatusCode status = lex_reject_extra(lexed, keys, 4);
    if (status != ST_OK) return status;
    if ((status = lex_require(lexed, "id", id, sizeof(id))) != ST_OK) return status;
    if ((status = lex_require(lexed, "name", name, sizeof(name))) != ST_OK) return status;
    if ((status = lex_word(lexed, "plan", kPlans, 3, true, "", plan, sizeof(plan))) != ST_OK) return status;
    if ((status = lex_int(lexed, "baseline", 0, 800, true, 0, &baseline)) != ST_OK) return status;
    return ops_register(engine, id, name, plan, baseline, out, cap);
}

static StatusCode handle_milestone(OperationEngine *engine, const Lexed *lexed,
                                   char *out, size_t cap) {
    static const char *const keys[] = {"id", "kind", "points"};
    char id[PID_CAP];
    char kind[KIND_CAP];
    int64_t points = 0;
    StatusCode status = lex_reject_extra(lexed, keys, 3);
    if (status != ST_OK) return status;
    if ((status = lex_require(lexed, "id", id, sizeof(id))) != ST_OK) return status;
    if ((status = lex_word(lexed, "kind", kKinds, 3, true, "", kind, sizeof(kind))) != ST_OK) return status;
    if ((status = lex_int(lexed, "points", 0, 200, true, 0, &points)) != ST_OK) return status;
    return ops_milestone(engine, id, kind, points, out, cap);
}

static StatusCode handle_update(OperationEngine *engine, const Lexed *lexed,
                                char *out, size_t cap) {
    static const char *const keys[] = {"id", "status"};
    char id[PID_CAP];
    char status_value[STATUS_CAP];
    StatusCode status = lex_reject_extra(lexed, keys, 2);
    if (status != ST_OK) return status;
    if ((status = lex_require(lexed, "id", id, sizeof(id))) != ST_OK) return status;
    if ((status = lex_word(lexed, "status", kStatuses, 3, true, "", status_value,
                           sizeof(status_value))) != ST_OK) return status;
    return ops_update(engine, id, status_value, out, cap);
}

static StatusCode handle_filter(OperationEngine *engine, const Lexed *lexed,
                                char *out, size_t cap) {
    static const char *const keys[] = {"status", "plan", "min_score", "kind", "sort", "k"};
    (void)out;
    (void)cap;
    static const char *const sorts[] = {"score", "id", "name"};
    char status_value[STATUS_CAP];
    char plan_value[PLAN_CAP];
    char kind_value[KIND_CAP];
    char sort_value[8];
    int64_t min_score = 0;
    int64_t limit = 0;
    SearchFilter filter;
    memset(&filter, 0, sizeof(filter));
    StatusCode status = lex_reject_extra(lexed, keys, 6);
    if (status != ST_OK) return status;
    filter.has_min = lex_has(lexed, "min_score") ? true : false;
    if (lex_has(lexed, "status")) {
        if ((status = lex_word(lexed, "status", kStatuses, 3, true, "", status_value,
                               sizeof(status_value))) != ST_OK) return status;
        filter.status = status_value;
    }
    if (lex_has(lexed, "plan")) {
        if ((status = lex_word(lexed, "plan", kPlans, 3, true, "", plan_value,
                               sizeof(plan_value))) != ST_OK) return status;
        filter.plan = plan_value;
    }
    if (lex_has(lexed, "kind")) {
        if ((status = lex_word(lexed, "kind", kKinds, 3, true, "", kind_value,
                               sizeof(kind_value))) != ST_OK) return status;
        filter.kind = kind_value;
    }
    if ((status = lex_int(lexed, "min_score", 0, 1000, false, 0, &min_score)) != ST_OK) return status;
    filter.min_score = min_score;
    if ((status = lex_word(lexed, "sort", sorts, 3, false, "score", sort_value,
                           sizeof(sort_value))) != ST_OK) return status;
    if ((status = lex_int(lexed, "k", 0, 100, false, 0, &limit)) != ST_OK) return status;
    Patient **rows = NULL;
    int count = 0;
    status = srch_filter(engine->registry, &filter, sort_value, limit, &rows, &count);
    if (status != ST_OK) return status;
    int64_t *scores = count > 0 ? malloc(sizeof(int64_t) * (size_t)count) : NULL;
    int64_t maximum = 0;
    for (int i = 0; i < count; ++i) {
        int64_t score = patient_score(rows[i]);
        if (scores != NULL) scores[i] = score;
        if (i == 0 || score > maximum) maximum = score;
    }
    char line[512];
    met_filter_header(count, met_mean(scores, count), met_median(scores, count),
                      maximum, line, sizeof(line));
    puts(line);
    for (int i = 0; i < count; ++i) {
        met_row(rows[i], line, sizeof(line));
        puts(line);
    }
    free(scores);
    free(rows);
    return ST_OK;
}

static StatusCode handle_leaderboard(OperationEngine *engine, const Lexed *lexed,
                                     char *out, size_t cap) {
    static const char *const keys[] = {"k"};
    (void)out;
    (void)cap;
    int64_t top = 0;
    StatusCode status = lex_reject_extra(lexed, keys, 1);
    if (status != ST_OK) return status;
    if ((status = lex_int(lexed, "k", 1, 50, true, 0, &top)) != ST_OK) return status;
    if (engine->registry->count == 0) return ST_EMPTY;
    Patient **rows = NULL;
    int count = 0;
    status = srch_leaderboard(engine->registry, top, &rows, &count);
    if (status != ST_OK) return status;
    int64_t *scores = count > 0 ? malloc(sizeof(int64_t) * (size_t)count) : NULL;
    for (int i = 0; i < count; ++i) {
        if (scores != NULL) scores[i] = patient_score(rows[i]);
    }
    char line[512];
    met_leaderboard_header(count, met_mean(scores, count), line, sizeof(line));
    puts(line);
    for (int i = 0; i < count; ++i) {
        met_rank_line(i + 1, rows[i], line, sizeof(line));
        puts(line);
    }
    free(scores);
    free(rows);
    return ST_OK;
}

static StatusCode handle_rollback(OperationEngine *engine, const Lexed *lexed,
                                  char *out, size_t cap) {
    static const char *const keys[] = {"id", "steps"};
    char id[PID_CAP];
    const char *pid = NULL;
    int64_t steps = 1;
    StatusCode status = lex_reject_extra(lexed, keys, 2);
    if (status != ST_OK) return status;
    if (lex_has(lexed, "id")) {
        if ((status = lex_require(lexed, "id", id, sizeof(id))) != ST_OK) return status;
        pid = id;
    }
    if ((status = lex_int(lexed, "steps", 1, 99, false, 1, &steps)) != ST_OK) return status;
    return ops_rollback(engine, pid, steps, out, cap);
}

static StatusCode dispatch(OperationEngine *engine, const Lexed *lexed,
                           char *out, size_t cap, bool *stop) {
    *stop = false;
    if (strcmp(lexed->command, "EXIT") == 0 || strcmp(lexed->command, "QUIT") == 0) {
        *stop = true;
        return ST_OK;
    }
    if (strcmp(lexed->command, "REGISTER") == 0) return handle_register(engine, lexed, out, cap);
    if (strcmp(lexed->command, "MILESTONE") == 0) return handle_milestone(engine, lexed, out, cap);
    if (strcmp(lexed->command, "UPDATE") == 0) return handle_update(engine, lexed, out, cap);
    if (strcmp(lexed->command, "REPORT") == 0) {
        static const char *const keys[] = {"id"};
        char id[PID_CAP];
        StatusCode status = lex_reject_extra(lexed, keys, 1);
        if (status != ST_OK) return status;
        if ((status = lex_require(lexed, "id", id, sizeof(id))) != ST_OK) return status;
        return ops_report(engine, id, out, cap);
    }
    if (strcmp(lexed->command, "FILTER") == 0) return handle_filter(engine, lexed, out, cap);
    if (strcmp(lexed->command, "LEADERBOARD") == 0) return handle_leaderboard(engine, lexed, out, cap);
    if (strcmp(lexed->command, "ROLLBACK") == 0) return handle_rollback(engine, lexed, out, cap);
    return ST_UNKNOWN;
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    char input[LINE_CAP + 2];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        if (line_blank(input)) {
            continue;
        }
        Lexed lexed;
        StatusCode status = lex_line(input, &lexed);
        char out[1024];
        out[0] = '\0';
        bool stop = false;
        if (status == ST_OK) {
            status = dispatch(&engine, &lexed, out, sizeof(out), &stop);
        }
        if (stop) {
            break;
        }
        if (status == ST_OK && out[0] != '\0') {
            puts(out);
        } else if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
        }
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
