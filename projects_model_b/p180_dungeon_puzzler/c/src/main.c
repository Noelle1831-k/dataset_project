#include "common.h"

static void handle_init(GameState *game, Journal *journal, const Args *args,
                        char *out, size_t cap) {
    const i64 maxhp = lex_arg_int(args, "maxhp", DEFAULT_MAXHP);
    const i64 focus = lex_arg_int(args, "focus", DEFAULT_FOCUS);
    reg_reset(game, maxhp, focus);
    jrn_clear(journal);
    snprintf(out, cap, "OK INIT maxhp=%" PRId64 " focus=%" PRId64 " hp=%" PRId64,
             maxhp, focus, game->hp);
}

static int dispatch(GameState *game, Journal *journal, const char *cmd,
                    const Args *args, char *out, size_t cap) {
    if (strcmp(cmd, "EXIT") == 0 || strcmp(cmd, "QUIT") == 0) {
        snprintf(out, cap, "OK BYE");
        return 1;
    }
    if (strcmp(cmd, "INIT") == 0) {
        handle_init(game, journal, args, out, cap);
        return 0;
    }
    if (strcmp(cmd, "ROOM") == 0) {
        ops_room(game, journal, args, out, cap);
        return 0;
    }
    if (strcmp(cmd, "ENTER") == 0) {
        ops_enter(game, journal, args, out, cap);
        return 0;
    }
    if (strcmp(cmd, "HINT") == 0) {
        ops_hint(game, journal, args, out, cap);
        return 0;
    }
    if (strcmp(cmd, "SOLVE") == 0) {
        ops_solve(game, journal, args, out, cap);
        return 0;
    }
    if (!game->initialized) {
        snprintf(out, cap, "ERR STATE not_init");
        return 0;
    }
    if (strcmp(cmd, "ROLLBACK") == 0) {
        jrn_rollback(game, journal, lex_arg_int(args, "n", 1), out, cap);
        return 0;
    }
    if (strcmp(cmd, "FILTER") == 0) {
        Room picked[MAX_ROOMS];
        const int count = srch_select(game, args, picked, MAX_ROOMS);
        met_filter(picked, count, out, cap);
        return 0;
    }
    if (strcmp(cmd, "STATS") == 0) {
        met_stats(game, out, cap);
        return 0;
    }
    snprintf(out, cap, "ERR SYNTAX unknown_cmd=%s", cmd);
    return 0;
}

int main(void) {
    static GameState game;
    static Journal journal;
    static char out[24000];
    char line[2048];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *trimmed = lex_trim(line);
        if (trimmed[0] == '\0') {
            continue;
        }
        char cmd[64];
        Args args;
        char err[160];
        if (!lex_parse_line(trimmed, cmd, &args, err, sizeof(err))) {
            if (err[0] != '\0') {
                printf("%s\n", err);
            }
            continue;
        }
        if (!lex_validate(cmd, &args, err, sizeof(err))) {
            printf("%s\n", err);
            continue;
        }
        out[0] = '\0';
        const int stop = dispatch(&game, &journal, cmd, &args, out, sizeof(out));
        if (out[0] != '\0') {
            fputs(out, stdout);
            fputc('\n', stdout);
        }
        if (stop != 0) {
            break;
        }
    }
    return 0;
}
