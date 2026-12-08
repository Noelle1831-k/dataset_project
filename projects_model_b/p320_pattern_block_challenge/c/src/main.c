#include "common.h"

static bool dispatch(Game *game, const char *command, const Args *args, char *out, size_t cap, Error *err) {
    if (strcmp(command, "INIT") == 0) return ops_init(game, args, out, cap, err);
    if (strcmp(command, "PLACE") == 0) return ops_place(game, args, out, cap, err);
    if (strcmp(command, "MOVE") == 0) return ops_move(game, args, out, cap, err);
    if (strcmp(command, "REMOVE") == 0) return ops_remove(game, args, out, cap, err);
    if (strcmp(command, "UNDO") == 0) {
        if (!game->initialized) { err_set(err, "NO_INIT"); return false; }
        return jrn_undo(game, args, out, cap, err);
    }
    if (strcmp(command, "REPORT") == 0) {
        QueryResult result;
        bool ok;
        if (!game->initialized) { err_set(err, "NO_INIT"); return false; }
        if (!srch_execute(game, args, &result, err)) return false;
        ok = met_render(game, result.rows, result.count, result.hint,
                        result.empty_row, result.empty_col, out, cap);
        srch_free(&result);
        if (!ok) { err_set(err, "ARG"); return false; }
        return true;
    }
    err_set(err, "CMD");
    return false;
}

int main(void) {
    Game game;
    char line[1024];
    char out[OUT_CAP];
    game.initialized = false;
    game.level = 0;
    game.rows = 0;
    game.cols = 0;
    reg_init(&game.registry);
    jrn_init(&game.journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        Error err;
        int parsed_status;
        size_t length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') line[--length] = '\0';
        if (length > 0 && line[length - 1] == '\r') line[--length] = '\0';
        memset(&err, 0, sizeof(err));
        parsed_status = lex_parse(line, &parsed, &err);
        if (parsed_status == 0) continue;
        if (parsed_status < 0) {
            printf("ERR %s\n", err.code);
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (!lex_no_args(&parsed.args, &err)) {
                printf("ERR %s\n", err.code);
                continue;
            }
            break;
        }
        if (dispatch(&game, parsed.command, &parsed.args, out, sizeof(out), &err)) {
            printf("%s\n", out);
        } else {
            printf("ERR %s\n", err.code);
        }
    }
    reg_clear(&game.registry);
    jrn_clear(&game.journal);
    return 0;
}
