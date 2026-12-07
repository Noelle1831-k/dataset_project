#include "common.h"

static void do_plan(const Registry *registry, const LexResult *args) {
    static const char *allowed[] = {"day", "limit"};
    static const char *required[] = {"day"};
    if (lex_reject_unknown(args, allowed, 2)) {
        lex_print_error("ARG_SYNTAX");
        return;
    }
    if (lex_missing(args, required, 1) != NULL) {
        lex_print_error("ARG_MISSING");
        return;
    }
    int64_t day = 0;
    if (!lex_decode_int(lex_arg(args, "day"), &day)) {
        lex_print_error("ARG_TYPE");
        return;
    }
    if (!dom_in_range(day, 0, 6)) {
        lex_print_error("RANGE");
        return;
    }
    int64_t limit = 3;
    const char *limit_text = lex_arg(args, "limit");
    if (limit_text != NULL && !lex_decode_int(limit_text, &limit)) {
        lex_print_error("ARG_TYPE");
        return;
    }
    if (!dom_in_range(limit, 1, 10)) {
        lex_print_error("RANGE");
        return;
    }
    const Task *selected[MAX_PLAN];
    size_t count = srch_select_plan(registry, day, limit, selected);
    PlanResult plan = srch_build_plan(selected, count);
    srch_print_plan(day, &plan);
}

static int64_t distinct_days(const Registry *registry) {
    bool seen[7] = {false, false, false, false, false, false, false};
    for (size_t index = 0; index < registry->count; index++) {
        seen[registry->items[index]->day] = true;
    }
    int64_t count = 0;
    for (int day = 0; day < 7; day++) {
        if (seen[day]) {
            count++;
        }
    }
    return count;
}

static Task **collect_day(const Registry *registry, int64_t day, size_t *out_count) {
    *out_count = 0;
    if (registry->count == 0) {
        return NULL;
    }
    Task **items = (Task **)malloc(registry->count * sizeof(Task *));
    if (items == NULL) {
        return NULL;
    }
    size_t count = 0;
    for (size_t index = 0; index < registry->count; index++) {
        if (registry->items[index]->day == day) {
            items[count++] = registry->items[index];
        }
    }
    *out_count = count;
    return items;
}

static void do_report(const Registry *registry, const LexResult *args) {
    static const char *allowed[] = {"day"};
    if (lex_reject_unknown(args, allowed, 1)) {
        lex_print_error("ARG_SYNTAX");
        return;
    }
    bool scoped = false;
    int64_t day = 0;
    const char *day_text = lex_arg(args, "day");
    if (day_text != NULL && strcmp(day_text, "all") != 0) {
        if (!lex_decode_int(day_text, &day)) {
            lex_print_error("ARG_TYPE");
            return;
        }
        if (!dom_in_range(day, 0, 6)) {
            lex_print_error("RANGE");
            return;
        }
        scoped = true;
    }
    if (!scoped) {
        ReportStats stats = met_build_report(registry->items, registry->count, "all", distinct_days(registry));
        met_print_report(&stats);
        return;
    }
    size_t count = 0;
    Task **subset = collect_day(registry, day, &count);
    char scope[16];
    snprintf(scope, sizeof(scope), "d%" PRId64, day);
    ReportStats stats = met_build_report(subset, count, scope, 1);
    met_print_report(&stats);
    free(subset);
}

static void do_leaderboard(const Registry *registry, const LexResult *args) {
    static const char *allowed[] = {"k", "day"};
    if (lex_reject_unknown(args, allowed, 2)) {
        lex_print_error("ARG_SYNTAX");
        return;
    }
    int64_t limit = 3;
    bool has_day = false;
    int64_t day_filter = 0;
    const char *k_text = lex_arg(args, "k");
    if (k_text != NULL && !lex_decode_int(k_text, &limit)) {
        lex_print_error("ARG_TYPE");
        return;
    }
    if (!dom_in_range(limit, 1, 10)) {
        lex_print_error("RANGE");
        return;
    }
    const char *day_text = lex_arg(args, "day");
    if (day_text != NULL && strcmp(day_text, "all") != 0) {
        if (!lex_decode_int(day_text, &day_filter)) {
            lex_print_error("ARG_TYPE");
            return;
        }
        if (!dom_in_range(day_filter, 0, 6)) {
            lex_print_error("RANGE");
            return;
        }
        has_day = true;
    }
    RankRow rows[7];
    size_t count = srch_leaderboard(registry, limit, has_day, day_filter, rows);
    srch_print_leaderboard(rows, count);
}

static void do_rollback(Journal *journal, Registry *registry, const LexResult *args) {
    static const char *allowed[] = {"n"};
    static const char *required[] = {"n"};
    if (lex_reject_unknown(args, allowed, 1)) {
        lex_print_error("ARG_SYNTAX");
        return;
    }
    if (lex_missing(args, required, 1) != NULL) {
        lex_print_error("ARG_MISSING");
        return;
    }
    int64_t count = 0;
    if (!lex_decode_int(lex_arg(args, "n"), &count)) {
        lex_print_error("ARG_TYPE");
        return;
    }
    if (!dom_in_range(count, 1, 50)) {
        lex_print_error("RANGE");
        return;
    }
    int64_t applied = jrn_rollback(journal, registry, count);
    printf("OK ROLLBACK requested=%" PRId64 " applied=%" PRId64 " size=%" PRId64 "\n",
           count, applied, (int64_t)jrn_size(journal));
}

static void dispatch(LexResult *parsed, Registry *registry, Journal *journal, OpsEngine *engine) {
    if (strcmp(parsed->cmd, "REGISTER") == 0) {
        ops_add_task(engine, parsed);
    } else if (strcmp(parsed->cmd, "UPDATE") == 0) {
        ops_update(engine, parsed);
    } else if (strcmp(parsed->cmd, "REMOVE") == 0) {
        ops_remove(engine, parsed);
    } else if (strcmp(parsed->cmd, "PLAN") == 0) {
        do_plan(registry, parsed);
    } else if (strcmp(parsed->cmd, "REPORT") == 0) {
        do_report(registry, parsed);
    } else if (strcmp(parsed->cmd, "LEADERBOARD") == 0) {
        do_leaderboard(registry, parsed);
    } else if (strcmp(parsed->cmd, "ROLLBACK") == 0) {
        do_rollback(journal, registry, parsed);
    } else {
        lex_print_error("UNKNOWN_CMD");
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    OpsEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexResult parsed;
        lex_line(line, &parsed);
        if (parsed.bad) {
            lex_print_error("ARG_SYNTAX");
            continue;
        }
        if (parsed.cmd[0] == '\0') {
            continue;
        }
        if (strcmp(parsed.cmd, "EXIT") == 0 || strcmp(parsed.cmd, "QUIT") == 0) {
            break;
        }
        dispatch(&parsed, &registry, &journal, &engine);
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
