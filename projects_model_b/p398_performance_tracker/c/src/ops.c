#include "common.h"

static void ops_fail(OpResult *result, const char *error) {
    result->ok = false;
    result->output[0] = '\0';
    snprintf(result->error, sizeof(result->error), "%s", error);
}

static void ops_success(OpResult *result, const char *output) {
    result->ok = true;
    result->error[0] = '\0';
    snprintf(result->output, sizeof(result->output), "%s", output);
}

void ops_register(OperationEngine *engine, const ParsedLine *parsed, OpResult *result) {
    const char *allowed[] = {"name", "sport"};
    const char *required[] = {"name", "sport"};
    const char *error = "ARG";
    char name[MAX_WORD + 1];
    char sport[MAX_WORD + 1];
    if (!lex_check_keys(parsed, allowed, 2, required, 2, &error)) {
        ops_fail(result, error);
        return;
    }
    if (!lex_decode_word(lex_arg(parsed, "name"), MAX_WORD, name) ||
        !lex_decode_word(lex_arg(parsed, "sport"), MAX_WORD, sport)) {
        ops_fail(result, "ARG");
        return;
    }
    if (reg_get(&engine->registry, name) != NULL) {
        ops_fail(result, "EXISTS");
        return;
    }
    Player player;
    dom_init_player(&player, name, sport);
    if (!reg_add(&engine->registry, &player)) {
        ops_fail(result, "EXISTS");
        return;
    }
    char output[OUT_CAP];
    snprintf(output, sizeof(output), "OK REGISTER name=%s sport=%s", name, sport);
    ops_success(result, output);
}

void ops_update(OperationEngine *engine, const ParsedLine *parsed, OpResult *result) {
    const char *allowed[] = {"player", "metric", "value"};
    const char *required[] = {"player", "metric", "value"};
    const char *error = "ARG";
    char name[MAX_WORD + 1];
    char metric[MAX_WORD + 1];
    int64_t value = 0;
    if (!lex_check_keys(parsed, allowed, 3, required, 3, &error)) {
        ops_fail(result, error);
        return;
    }
    if (!lex_decode_word(lex_arg(parsed, "player"), MAX_WORD, name) ||
        !lex_metric_name(parsed, metric) ||
        !lex_bounded(parsed, "value", 0, 100, &value, &error)) {
        ops_fail(result, "ARG");
        return;
    }
    Player *player = reg_get(&engine->registry, name);
    if (player == NULL) {
        ops_fail(result, "NOT_FOUND");
        return;
    }
    Player before = *player;
    player->metrics[dom_metric_index(metric)] = value;
    reg_note_update(&engine->registry);
    jrn_record(&engine->journal, &before, player);
    char output[OUT_CAP];
    snprintf(output, sizeof(output),
             "OK UPDATE player=%s metric=%s value=%" PRId64 " total=%" PRId64,
             name, metric, value, dom_total(player));
    ops_success(result, output);
}

void ops_remove(OperationEngine *engine, const ParsedLine *parsed, OpResult *result) {
    const char *allowed[] = {"player"};
    const char *required[] = {"player"};
    const char *error = "ARG";
    char name[MAX_WORD + 1];
    if (!lex_check_keys(parsed, allowed, 1, required, 1, &error)) {
        ops_fail(result, error);
        return;
    }
    if (!lex_decode_word(lex_arg(parsed, "player"), MAX_WORD, name)) {
        ops_fail(result, "ARG");
        return;
    }
    if (reg_get(&engine->registry, name) == NULL) {
        ops_fail(result, "NOT_FOUND");
        return;
    }
    reg_remove(&engine->registry, name);
    jrn_clear(&engine->journal, name);
    char output[OUT_CAP];
    snprintf(output, sizeof(output), "OK REMOVE player=%s", name);
    ops_success(result, output);
}

void ops_rollback(OperationEngine *engine, const ParsedLine *parsed, OpResult *result) {
    const char *allowed[] = {"player", "steps"};
    const char *required[] = {"player", "steps"};
    const char *error = "ARG";
    char name[MAX_WORD + 1];
    int64_t steps = 0;
    if (!lex_check_keys(parsed, allowed, 2, required, 2, &error)) {
        ops_fail(result, error);
        return;
    }
    if (!lex_decode_word(lex_arg(parsed, "player"), MAX_WORD, name) ||
        !lex_bounded(parsed, "steps", 1, 100, &steps, &error)) {
        ops_fail(result, "ARG");
        return;
    }
    Player *player = reg_get(&engine->registry, name);
    if (player == NULL) {
        ops_fail(result, "NOT_FOUND");
        return;
    }
    int actual = jrn_rollback(&engine->journal, player, (int)steps);
    char output[OUT_CAP];
    snprintf(output, sizeof(output),
             "OK ROLLBACK player=%s steps=%d total=%" PRId64,
             name, actual, dom_total(player));
    ops_success(result, output);
}
