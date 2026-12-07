#include "common.h"

static void upper_token(char *token) {
    for (size_t index = 0; token[index] != '\0'; index++) {
        token[index] = (char)toupper((unsigned char)token[index]);
    }
}

static void route(char tokens[][TOKEN_MAX], int n, OpEngine *engine, Registry *registry, Result *result) {
    char command[TOKEN_MAX];
    strcpy(command, tokens[0]);
    upper_token(command);
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (n != 1) res_add(result, "ERR ARGS");
        else result->stop = 1;
        return;
    }
    if (strcmp(command, "CREATE") == 0) { ops_create(engine, tokens + 1, n - 1, result); return; }
    if (strcmp(command, "UPDATE") == 0) { ops_update(engine, tokens + 1, n - 1, result); return; }
    if (strcmp(command, "REMOVE") == 0) { ops_remove(engine, tokens + 1, n - 1, result); return; }
    if (strcmp(command, "ROLLBACK") == 0) { ops_rollback(engine, tokens + 1, n - 1, result); return; }
    if (strcmp(command, "FILTER") == 0) {
        if (n != 3) { res_add(result, "ERR ARGS"); return; }
        char status[TOKEN_MAX];
        strcpy(status, tokens[1]);
        upper_token(status);
        if (strcmp(status, "ANY") != 0 && !dom_valid_status(status)) { res_add(result, "ERR STATUS"); return; }
        int64_t minimum;
        char error[8];
        if (!lex_bounded(tokens[2], 1, 5, &minimum, error)) {
            char message[LINE_MAX_LEN];
            snprintf(message, LINE_MAX_LEN, "ERR %s", error);
            res_add(result, message);
            return;
        }
        Task matches[MAX_TASKS];
        int count = srch_filter(registry, status, minimum, matches, MAX_TASKS);
        char line[LINE_MAX_LEN];
        for (int index = 0; index < count; index++) {
            dom_render_task(&matches[index], line);
            res_add(result, line);
        }
        met_count_line(count, line);
        res_add(result, line);
        return;
    }
    if (strcmp(command, "DASHBOARD") == 0) {
        if (n != 2) { res_add(result, "ERR ARGS"); return; }
        if (!lex_identifier(tokens[1])) { res_add(result, "ERR NAME"); return; }
        Summary summary;
        met_dashboard(registry, tokens[1], &summary);
        char line[LINE_MAX_LEN];
        met_dashboard_line(&summary, line);
        res_add(result, line);
        return;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        if (n != 2) { res_add(result, "ERR ARGS"); return; }
        int64_t limit;
        char error[8];
        if (!lex_bounded(tokens[1], 1, 10, &limit, error)) {
            char message[LINE_MAX_LEN];
            snprintf(message, LINE_MAX_LEN, "ERR %s", error);
            res_add(result, message);
            return;
        }
        RankRow rows[MAX_TASKS];
        int count = srch_leaderboard(registry, limit, rows, MAX_TASKS);
        char line[LINE_MAX_LEN];
        for (int index = 0; index < count; index++) {
            met_rank_line(index + 1, &rows[index], line);
            res_add(result, line);
        }
        met_count_line(count, line);
        res_add(result, line);
        return;
    }
    res_add(result, "ERR CMD");
}

int main(void) {
    Registry registry;
    Journal journal;
    OpEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    char input[4096];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_MAX];
        int count = lex_tokenize(input, tokens, MAX_TOKENS);
        if (count == 0) continue;
        Result result;
        memset(&result, 0, sizeof(result));
        route(tokens, count, &engine, &registry, &result);
        for (int64_t index = 0; index < result.count; index++) printf("%s\n", result.lines[index]);
        if (result.stop) break;
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
