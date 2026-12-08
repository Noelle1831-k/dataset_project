#include "common.h"

static bool execute(const LexLine *line, OperationEngine *engine) {
    const char *command = line->command;
    Error err;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (line->arg_count != 0) {
            err_set(&err, "SYNTAX", "");
            char message[128];
            lex_format_error(&err, message, sizeof(message));
            printf("%s\n", message);
            return false;
        }
        return true;
    }
    if (strcmp(command, "REGISTER") == 0) {
        Game game;
        if (!ops_register(engine, line, &game, &err)) goto failed;
        printf("OK REGISTER id=%s total=%zu\n", game.id, engine->registry.count);
    } else if (strcmp(command, "UPDATE") == 0) {
        UpdateOutcome outcome;
        if (!ops_update(engine, line, &outcome, &err)) goto failed;
        printf("OK UPDATE id=%s changed=%d total=%zu\n", outcome.game.id, outcome.changed,
               engine->registry.count);
    } else if (strcmp(command, "REMOVE") == 0) {
        Game game;
        if (!ops_remove(engine, line, &game, &err)) goto failed;
        printf("OK REMOVE id=%s total=%zu\n", game.id, engine->registry.count);
    } else if (strcmp(command, "PREF") == 0) {
        if (!ops_set_preferences(engine, line, &err)) goto failed;
        char output[512];
        met_render_pref(&engine->pref, output, sizeof(output));
        printf("%s\n", output);
    } else if (strcmp(command, "RECOMMEND") == 0) {
        int top = 0;
        if (!ops_recommend_top(engine, line, &top, &err)) goto failed;
        ScoredGame ranked[REG_MAX_GAMES];
        size_t count = srch_rank(engine->registry.games, engine->registry.count, &engine->pref,
                                 top, ranked);
        printf("OK RECOMMEND count=%zu\n", count);
        char output[1024];
        for (size_t index = 0; index < count; ++index) {
            met_render_game((int)(index + 1), &ranked[index].game, ranked[index].score,
                            output, sizeof(output));
            printf("%s\n", output);
        }
    } else if (strcmp(command, "ROLLBACK") == 0) {
        RollbackOutcome outcome;
        if (!ops_rollback(engine, line, &outcome, &err)) goto failed;
        printf("OK ROLLBACK steps=%" PRId64 " history=%zu total=%zu pref=%s\n",
               outcome.steps, outcome.remaining, engine->registry.count,
               outcome.has_pref ? "set" : "none");
    } else if (strcmp(command, "STATS") == 0) {
        if (line->arg_count != 0) {
            err_set(&err, "SYNTAX", "");
            goto failed;
        }
        CatalogStats stats;
        met_compute(engine->registry.games, engine->registry.count, &stats);
        char output[512];
        met_render_stats(&stats, output, sizeof(output));
        printf("%s\n", output);
    } else {
        printf("ERR UNKNOWN_COMMAND cmd=%s\n", command);
    }
    return false;
failed:
    {
        char message[160];
        lex_format_error(&err, message, sizeof(message));
        printf("%s\n", message);
    }
    return false;
}

int main(void) {
    OperationEngine engine;
    ops_init(&engine);
    char raw[MAX_LINE_LEN];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Error err;
        LexLine line;
        if (!lex_parse_line(raw, &line, &err)) {
            char message[160];
            lex_format_error(&err, message, sizeof(message));
            printf("%s\n", message);
            continue;
        }
        if (!line.present) continue;
        if (execute(&line, &engine)) break;
    }
    ops_free(&engine);
    return 0;
}
