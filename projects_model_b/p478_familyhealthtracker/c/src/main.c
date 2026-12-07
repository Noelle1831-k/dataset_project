#include "common.h"

static void upper_word(char *word)
{
    for (size_t i = 0; word[i] != '\0'; i++) {
        word[i] = (char)toupper((unsigned char)word[i]);
    }
}

static LexTokens argument_tokens(const LexTokens *tokens)
{
    LexTokens rest;
    rest.count = tokens->count > 0 ? tokens->count - 1 : 0;
    for (int i = 1; i < tokens->count; i++) {
        rest.items[i - 1] = tokens->items[i];
    }
    return rest;
}

static void perform_report(OperationEngine *engine, const LexTokens *tokens,
                           char *out, size_t cap)
{
    ArgList args;
    if (!lex_decode(tokens, &args)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (lex_has(&args, "id") && args.count == 1) {
        Member *member = reg_find(engine->registry, lex_get(&args, "id"));
        if (member == NULL) {
            snprintf(out, cap, "ERR NOT_FOUND");
            return;
        }
        Appointment rows[MAX_APPOINTMENTS];
        int appointments = reg_appointments_for(engine->registry, member->id, rows,
                                                MAX_APPOINTMENTS);
        met_member_report(member, appointments, srch_next_day(engine->registry, member->id),
                          out, cap);
        return;
    }
    static const char *allowed[] = {"metric", "top", "role", "min_age", "max_age", NULL};
    for (int i = 0; i < args.count; i++) {
        bool known = false;
        for (int j = 0; allowed[j] != NULL; j++) {
            if (strcmp(args.keys[i], allowed[j]) == 0) known = true;
        }
        if (!known) {
            snprintf(out, cap, "ERR SYNTAX");
            return;
        }
    }
    const char *metric = lex_get(&args, "metric");
    const char *top_text = lex_get(&args, "top");
    int top = 0;
    if (metric == NULL || top_text == NULL || !lex_parse_int(top_text, 1, 20, &top) ||
        (strcmp(metric, "score") != 0 && strcmp(metric, "bmi") != 0 &&
         strcmp(metric, "steps") != 0 && strcmp(metric, "weight") != 0 &&
         strcmp(metric, "logs") != 0)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    int role = -1;
    if (lex_has(&args, "role")) {
        role = dom_role_from_text(lex_get(&args, "role"));
        if (role < 0) {
            snprintf(out, cap, "ERR BAD_ARG");
            return;
        }
    }
    const char *low_text = lex_has(&args, "min_age") ? lex_get(&args, "min_age") : "0";
    const char *high_text = lex_has(&args, "max_age") ? lex_get(&args, "max_age") : "120";
    int low = 0;
    int high = 0;
    if (!lex_parse_int(low_text, 0, 120, &low) ||
        !lex_parse_int(high_text, 0, 120, &high) || low > high) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    Member all[MAX_MEMBERS];
    Member selected[MAX_MEMBERS];
    Member ranked[MAX_MEMBERS];
    int all_count = reg_copy_members(engine->registry, all, MAX_MEMBERS);
    int selected_count = srch_filter(all, all_count, role, low, high, selected, MAX_MEMBERS);
    int ranked_count = srch_leaderboard(selected, selected_count, metric, top,
                                         ranked, MAX_MEMBERS);
    size_t used = 0;
    for (int i = 0; i < ranked_count; i++) {
        char line[256];
        met_rank_line(i + 1, &ranked[i], metric, line, sizeof(line));
        int written = snprintf(out + used, cap - used, "%s%s",
                               i == 0 ? "" : "\n", line);
        if (written < 0) break;
        used += (size_t)written;
        if (used >= cap) break;
    }
    char summary[256];
    met_summary(selected, selected_count, summary, sizeof(summary));
    snprintf(out + used, cap - used, "%s%s", used == 0 ? "" : "\n", summary);
}

static bool dispatch(OperationEngine *engine, char *command, const LexTokens *tokens,
                     char *out, size_t cap, bool *stop)
{
    LexTokens rest = argument_tokens(tokens);
    ArgList args;
    *stop = false;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (rest.count != 0) {
            snprintf(out, cap, "ERR SYNTAX");
            return true;
        }
        *stop = true;
        return true;
    }
    if (strcmp(command, "REPORT") == 0) {
        perform_report(engine, &rest, out, cap);
        return true;
    }
    if (!lex_decode(&rest, &args)) {
        snprintf(out, cap, "ERR SYNTAX");
        return true;
    }
    if (strcmp(command, "REGISTER") == 0) {
        ops_register(engine, &args, out, cap);
    } else if (strcmp(command, "UPDATE") == 0) {
        ops_update(engine, &args, out, cap);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(engine, &args, out, cap);
    } else if (strcmp(command, "LOG") == 0) {
        ops_log(engine, &args, out, cap);
    } else if (strcmp(command, "SCHEDULE") == 0) {
        ops_schedule(engine, &args, out, cap);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(engine, &args, out, cap);
    } else {
        snprintf(out, cap, "ERR UNKNOWN_COMMAND");
    }
    return true;
}

int main(void)
{
    Registry registry;
    Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexTokens tokens;
        if (!lex_tokenize(line, &tokens)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        char command[TOKEN_CAP];
        snprintf(command, sizeof(command), "%s", tokens.items[0].text);
        upper_word(command);
        char output[8192];
        bool stop = false;
        dispatch(&engine, command, &tokens, output, sizeof(output), &stop);
        if (stop) {
            break;
        }
        printf("%s\n", output);
    }
    jrn_free(&journal);
    return 0;
}
