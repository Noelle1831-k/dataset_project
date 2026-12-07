#include "common.h"

static void push_error(Result *result, const char *code) {
    res_push(result, code);
}

static void handle_register(OperationEngine *engine, char *tokens[], int count, Result *result) {
    Member member;
    if (!lex_expected(count, 4)) { push_error(result, "ERR ARG"); return; }
    if (!dom_build(tokens[1], tokens[2], tokens[3], &member)) { push_error(result, "ERR DOMAIN"); return; }
    if (reg_find(&engine->registry, member.id) >= 0) { push_error(result, "ERR EXISTS"); return; }
    if (reg_size(&engine->registry) >= REG_CAP) { push_error(result, "ERR LIMIT"); return; }
    jrn_record(&engine->journal, &engine->registry);
    reg_add(&engine->registry, &member);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK REGISTER id=%s", member.id);
    res_push(result, line);
}

static void handle_practice(OperationEngine *engine, char *tokens[], int count, Result *result) {
    char skill[16];
    int64_t points = 0;
    if (!lex_expected(count, 4)) { push_error(result, "ERR ARG"); return; }
    if (!lex_parse_skill(tokens[2], skill)) { push_error(result, "ERR DOMAIN"); return; }
    if (!lex_parse_i64(tokens[3], 0, 100, &points)) { push_error(result, "ERR ARG"); return; }
    int position = reg_find(&engine->registry, tokens[1]);
    if (position < 0) { push_error(result, "ERR NOT_FOUND"); return; }
    int index = dom_skill_index(skill);
    Member *member = &engine->registry.items[position];
    if (!dom_practice_allowed(member, index, points)) { push_error(result, "ERR LIMIT"); return; }
    jrn_record(&engine->journal, &engine->registry);
    member->skills[index] += points;
    member->sessions += 1;
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK PRACTICE id=%s skill=%s score=%" PRId64 " total=%" PRId64,
             member->id, skill, member->skills[index], dom_total(member));
    res_push(result, line);
}

static void handle_goal(OperationEngine *engine, char *tokens[], int count, Result *result) {
    char skill[16];
    int64_t target = 0;
    if (!lex_expected(count, 4)) { push_error(result, "ERR ARG"); return; }
    if (!lex_parse_skill(tokens[2], skill) || !lex_parse_i64(tokens[3], 0, 1000, &target)) {
        push_error(result, "ERR DOMAIN");
        return;
    }
    int position = reg_find(&engine->registry, tokens[1]);
    if (position < 0) { push_error(result, "ERR NOT_FOUND"); return; }
    jrn_record(&engine->journal, &engine->registry);
    Member *member = &engine->registry.items[position];
    member->goals[dom_skill_index(skill)] = target;
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK GOAL id=%s skill=%s target=%" PRId64, member->id, skill, target);
    res_push(result, line);
}

static void handle_report(OperationEngine *engine, char *tokens[], int count, Result *result) {
    if (!lex_expected(count, 2)) { push_error(result, "ERR ARG"); return; }
    int position = reg_find(&engine->registry, tokens[1]);
    if (position < 0) { push_error(result, "ERR NOT_FOUND"); return; }
    met_report_lines(&engine->registry.items[position], result);
}

static void handle_filter(OperationEngine *engine, char *tokens[], int count, Result *result) {
    char skill[16];
    int64_t low = 0, high = 0;
    if (!lex_expected(count, 4)) { push_error(result, "ERR ARG"); return; }
    if (!lex_parse_skill(tokens[1], skill) || !lex_parse_i64(tokens[2], 0, 1000, &low) ||
        !lex_parse_i64(tokens[3], 0, 1000, &high)) {
        push_error(result, "ERR DOMAIN");
        return;
    }
    if (low > high) { push_error(result, "ERR RANGE"); return; }
    srch_format_filter(skill, &engine->registry, low, high, result);
}

static void handle_leaderboard(OperationEngine *engine, char *tokens[], int count, Result *result) {
    char skill[16];
    int64_t limit = 0;
    if (!lex_expected(count, 3)) { push_error(result, "ERR ARG"); return; }
    if (!lex_parse_skill(tokens[1], skill) || !lex_parse_i64(tokens[2], 1, 100, &limit)) {
        push_error(result, "ERR DOMAIN");
        return;
    }
    srch_format_leaderboard(skill, &engine->registry, limit, result);
}

static void handle_rollback(OperationEngine *engine, char *tokens[], int count, Result *result) {
    int64_t requested = 0, depth = 0;
    if (!lex_expected(count, 2)) { push_error(result, "ERR ARG"); return; }
    if (!lex_parse_i64(tokens[1], 0, 1000, &requested)) { push_error(result, "ERR ARG"); return; }
    int applied = jrn_rollback(&engine->journal, &engine->registry, requested, &depth);
    char line[OUT_LINE_MAX];
    snprintf(line, sizeof(line), "OK ROLLBACK applied=%d depth=%" PRId64, applied, depth);
    res_push(result, line);
}

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal, 1200);
}

void ops_free(OperationEngine *engine) {
    jrn_free(&engine->journal);
}

Result ops_execute(OperationEngine *engine, char *tokens[], int count) {
    Result result;
    memset(&result, 0, sizeof(result));
    char command[16];
    lex_command(tokens, count, command);
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        result.stop = true;
        return result;
    }
    if (strcmp(command, "REGISTER") == 0) handle_register(engine, tokens, count, &result);
    else if (strcmp(command, "PRACTICE") == 0) handle_practice(engine, tokens, count, &result);
    else if (strcmp(command, "GOAL") == 0) handle_goal(engine, tokens, count, &result);
    else if (strcmp(command, "REPORT") == 0) handle_report(engine, tokens, count, &result);
    else if (strcmp(command, "FILTER") == 0) handle_filter(engine, tokens, count, &result);
    else if (strcmp(command, "LEADERBOARD") == 0) handle_leaderboard(engine, tokens, count, &result);
    else if (strcmp(command, "ROLLBACK") == 0) handle_rollback(engine, tokens, count, &result);
    else push_error(&result, "ERR CMD");
    return result;
}
