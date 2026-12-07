#include "common.h"

void app_dispatch(Engine *engine, const char *command, char **args, int arg_count)
{
    StatusCode status;
    if (strcmp(command, "REGISTER") == 0) {
        if (arg_count != 3) {
            met_error(ST_SYNTAX);
            return;
        }
        char id[ID_MAX + 1];
        status = lex_parse_id(args[0], id);
        if (status != ST_OK) {
            met_error(status);
            return;
        }
        int64_t reward = 0;
        status = lex_parse_i64(args[1], 0, REWARD_MAX, &reward);
        if (status != ST_OK) {
            met_error(status);
            return;
        }
        int64_t targets[OBJ_MAX];
        int target_count = 0;
        status = lex_parse_targets(args[2], targets, &target_count, OBJ_MAX);
        if (status != ST_OK) {
            met_error(status);
            return;
        }
        ops_register(engine, id, reward, targets, target_count);
        return;
    }
    if (strcmp(command, "ADVANCE") == 0) {
        if (arg_count != 3) {
            met_error(ST_SYNTAX);
            return;
        }
        char id[ID_MAX + 1];
        status = lex_parse_id(args[0], id);
        if (status != ST_OK) {
            met_error(status);
            return;
        }
        int64_t objective = 0;
        int64_t amount = 0;
        status = lex_parse_i64(args[1], 1, OBJ_MAX, &objective);
        if (status == ST_OK) {
            status = lex_parse_i64(args[2], 1, AMOUNT_MAX, &amount);
        }
        if (status != ST_OK) {
            met_error(status);
            return;
        }
        ops_advance(engine, id, (int)objective, amount);
        return;
    }
    if (strcmp(command, "COMPLETE") == 0) {
        if (arg_count != 1) {
            met_error(ST_SYNTAX);
            return;
        }
        char id[ID_MAX + 1];
        status = lex_parse_id(args[0], id);
        if (status != ST_OK) {
            met_error(status);
            return;
        }
        ops_complete(engine, id);
        return;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        if (arg_count != 1) {
            met_error(ST_SYNTAX);
            return;
        }
        int64_t steps = 0;
        status = lex_parse_i64(args[0], 1, ROLLBACK_MAX, &steps);
        if (status != ST_OK) {
            met_error(status);
            return;
        }
        ops_rollback(engine, steps);
        return;
    }
    if (strcmp(command, "FILTER") == 0) {
        if (arg_count < 1) {
            met_error(ST_SYNTAX);
            return;
        }
        if (reg_size(&engine->registry) == 0) {
            met_error(ST_EMPTY);
            return;
        }
        FilterSpec spec;
        status = lex_parse_filters(args, arg_count, &spec);
        if (status != ST_OK) {
            met_error(status);
            return;
        }
        srch_filter(engine->registry.items, engine->registry.size, &spec);
        return;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        if (arg_count != 1) {
            met_error(ST_SYNTAX);
            return;
        }
        int64_t count = 0;
        status = lex_parse_i64(args[0], 1, 10, &count);
        if (status != ST_OK) {
            met_error(status);
            return;
        }
        if (reg_size(&engine->registry) == 0) {
            met_error(ST_EMPTY);
            return;
        }
        srch_leaderboard(engine->registry.items, engine->registry.size, count);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (arg_count != 0) {
            met_error(ST_SYNTAX);
            return;
        }
        if (reg_size(&engine->registry) == 0) {
            met_error(ST_EMPTY);
            return;
        }
        met_report(engine->registry.items, engine->registry.size, engine->xp);
        return;
    }
    met_error(ST_COMMAND);
}

int app_run(void)
{
    static Engine engine;
    ops_init(&engine);
    char line[LINE_MAX_BYTES];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexLine lex;
        StatusCode status = lex_tokenize_line(line, &lex);
        if (status != ST_OK) {
            met_error(status);
            continue;
        }
        if (lex.count == 0) {
            continue;
        }
        char command[TOKEN_MAX];
        size_t length = strlen(lex.token[0]);
        memcpy(command, lex.token[0], length + 1);
        for (size_t i = 0; command[i] != '\0'; i++) {
            command[i] = (char)toupper((unsigned char)command[i]);
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (lex.count != 1) {
                met_error(ST_SYNTAX);
                continue;
            }
            break;
        }
        char *args[TOKEN_LIMIT];
        for (int i = 1; i < lex.count; i++) {
            args[i - 1] = lex.token[i];
        }
        app_dispatch(&engine, command, args, lex.count - 1);
    }
    return 0;
}

int main(void)
{
    return app_run();
}
