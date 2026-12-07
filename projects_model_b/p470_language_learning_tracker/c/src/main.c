#include "common.h"

static void route_report(const TokenList *tokens, Registry *registry, Output *out) {
    if (tokens->count < 2) {
        out_error(out, "SYNTAX");
        return;
    }
    if (strcmp(tokens->items[1], "ALL") == 0) {
        Options options;
        if (!lex_options(tokens, 2, &options)) {
            out_error(out, "BAD_ARG");
            return;
        }
        SearchQuery query;
        if (!srch_build_query(&options, &query)) {
            out_error(out, "BAD_ARG");
            return;
        }
        size_t count = 0;
        Learner **rows = reg_pointers(registry, &count);
        size_t selected = srch_filter(rows, count, &query);
        srch_sort(rows, selected, &query);
        for (size_t index = 0; index < selected; ++index) {
            if (out->count >= LTR_MAX_OUTPUT - 1) {
                break;
            }
            char line[LTR_LINE];
            met_render_detail(line, sizeof(line), "ROW", rows[index]);
            out_add(out, "%s", line);
        }
        Stats stats;
        met_calculate(rows, selected, &stats);
        char summary[LTR_LINE];
        met_render_summary(summary, sizeof(summary), &stats);
        out_add(out, "%s", summary);
        free(rows);
        return;
    }
    if (tokens->count != 2 || !lex_is_id(tokens->items[1])) {
        out_error(out, "SYNTAX");
        return;
    }
    const Learner *learner = reg_get_const(registry, tokens->items[1]);
    if (learner == NULL) {
        out_error(out, "NOT_FOUND");
        return;
    }
    char line[LTR_LINE];
    met_render_detail(line, sizeof(line), "REPORT", learner);
    out_add(out, "%s", line);
}

static void route_leaderboard(const TokenList *tokens, Registry *registry,
                              Output *out) {
    if (tokens->count != 3) {
        out_error(out, "SYNTAX");
        return;
    }
    const char *metric = tokens->items[1];
    if (strcmp(metric, "minutes") != 0 && strcmp(metric, "vocab") != 0
        && strcmp(metric, "grammar") != 0 && strcmp(metric, "mastery") != 0) {
        out_error(out, "BAD_ARG");
        return;
    }
    int64_t limit = 0;
    if (!lex_to_i64(tokens->items[2], 1, 100, &limit)) {
        out_error(out, "BAD_ARG");
        return;
    }
    size_t count = 0;
    Learner **rows = reg_pointers(registry, &count);
    size_t kept = srch_leaderboard(rows, count, metric, limit);
    if (kept == 0) {
        out_error(out, "EMPTY");
        free(rows);
        return;
    }
    for (size_t index = 0; index < kept; ++index) {
        char line[LTR_LINE];
        met_render_rank(line, sizeof(line), (int64_t)index + 1, rows[index],
                        metric, srch_metric_value(rows[index], metric));
        out_add(out, "%s", line);
    }
    free(rows);
}

static void execute(const TokenList *tokens, Registry *registry, Journal *journal,
                    Output *out) {
    out_init(out);
    const char *command = tokens->items[0];
    if (strcmp(command, "REGISTER") == 0) {
        int64_t target = 0;
        if (tokens->count != 4) {
            out_error(out, "SYNTAX");
            return;
        }
        if (!lex_is_id(tokens->items[1]) || !lex_is_name(tokens->items[2])
            || !lex_to_i64(tokens->items[3], 1, 10000, &target)) {
            out_error(out, "BAD_ARG");
            return;
        }
        ops_register(registry, journal, tokens->items[1], tokens->items[2],
                     target, out);
        return;
    }
    if (strcmp(command, "LOG") == 0) {
        if (tokens->count != 5) {
            out_error(out, "SYNTAX");
            return;
        }
        int64_t minutes = 0;
        int64_t vocab = 0;
        int64_t grammar = 0;
        if (!lex_is_id(tokens->items[1])
            || !lex_to_i64(tokens->items[2], 0, 1440, &minutes)
            || !lex_to_i64(tokens->items[3], 0, 1000, &vocab)
            || !lex_to_i64(tokens->items[4], 0, 1000, &grammar)) {
            out_error(out, "BAD_ARG");
            return;
        }
        ops_log(registry, journal, tokens->items[1], minutes, vocab, grammar, out);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        if (tokens->count != 4) {
            out_error(out, "SYNTAX");
            return;
        }
        if (!lex_is_id(tokens->items[1])) {
            out_error(out, "BAD_ARG");
            return;
        }
        ops_update(registry, journal, tokens->items[1], tokens->items[2],
                   tokens->items[3], out);
        return;
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (tokens->count != 2) {
            out_error(out, "SYNTAX");
            return;
        }
        ops_remove(registry, journal, tokens->items[1], out);
        return;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps = 0;
        if (tokens->count != 2) {
            out_error(out, "SYNTAX");
            return;
        }
        if (!lex_to_i64(tokens->items[1], 0, 1000, &steps)) {
            out_error(out, "BAD_ARG");
            return;
        }
        ops_rollback(journal, registry, steps, out);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        route_report(tokens, registry, out);
        return;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        route_leaderboard(tokens, registry, out);
        return;
    }
    out_error(out, "SYNTAX");
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        if (!lex_split(line, &tokens)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        if ((strcmp(tokens.items[0], "EXIT") == 0
             || strcmp(tokens.items[0], "QUIT") == 0) && tokens.count == 1) {
            break;
        }
        Output out;
        execute(&tokens, &registry, &journal, &out);
        for (int index = 0; index < out.count; ++index) {
            printf("%s\n", out.lines[index]);
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
