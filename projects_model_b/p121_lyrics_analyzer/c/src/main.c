#include "common.h"

static void main_dispatch(Engine *engine, const char *command, const char *rest,
                          Result *out) {
    if (strcmp(command, "REGISTER") == 0) {
        ops_register(engine, rest, out);
    } else if (strcmp(command, "LINE") == 0) {
        ops_line(engine, rest, out);
    } else if (strcmp(command, "UPDATE") == 0) {
        ops_update(engine, rest, out);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(engine, rest, out);
    } else if (strcmp(command, "REPORT") == 0) {
        ops_report(engine, rest, out);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(engine, rest, out);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        PairBag bag;
        const char *error = lex_split_pairs(rest, &bag);
        if (error != NULL) {
            res_add(out, "ERR %s", error);
        } else {
            srch_leaderboard(engine->repo, &bag, out);
        }
    } else {
        res_add(out, "ERR UNKNOWN_COMMAND");
    }
}

int main(void) {
    Registry *repo = reg_create();
    Journal journal;
    Engine engine;
    char raw[MAX_LINE];
    char command[MAX_LINE];
    char rest[MAX_TEXT];
    static Result result;
    size_t i;

    if (repo == NULL) {
        return 0;
    }
    jrn_init(&journal);
    engine.repo = repo;
    engine.journal = &journal;
    while (fgets(raw, sizeof raw, stdin) != NULL) {
        if (!lex_command(raw, command, sizeof command, rest, sizeof rest)) {
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        res_clear(&result);
        main_dispatch(&engine, command, rest, &result);
        for (i = 0; i < (size_t)result.count; i++) {
            puts(result.lines[i]);
        }
    }
    jrn_free(&journal);
    reg_free(repo);
    return 0;
}
