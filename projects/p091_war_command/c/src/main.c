#include "app.h"

void handle_command(Game *game, char tokens[MAX_ARGS][MAX_TOKEN], int ntok,
                    OutBuf *out)
{
    const char *command = tokens[0];
    if (strcmp(command, "INIT") == 0) {
        if (ntok != 3) {
            out_emit(out, err_line("BAD_SYNTAX"));
            return;
        }
        long long gold = 0;
        long long cap = 0;
        if (!parse_non_negative(tokens[1], &gold) ||
            !parse_non_negative(tokens[2], &cap)) {
            out_emit(out, err_line("BAD_INT"));
            return;
        }
        cmd_init(game, gold, cap, out);
        return;
    }
    if (strcmp(command, "RECRUIT") == 0) {
        if (ntok != 4) {
            out_emit(out, err_line("BAD_SYNTAX"));
            return;
        }
        cmd_recruit(game, tokens[1], tokens[2], tokens[3], out);
        return;
    }
    if (strcmp(command, "DEPLOY") == 0) {
        if (ntok != 3) {
            out_emit(out, err_line("BAD_SYNTAX"));
            return;
        }
        cmd_deploy(game, tokens[1], tokens[2], out);
        return;
    }
    if (strcmp(command, "ATTACK") == 0) {
        if (ntok != 3) {
            out_emit(out, err_line("BAD_SYNTAX"));
            return;
        }
        cmd_attack(game, tokens[1], tokens[2], out);
        return;
    }
    if (strcmp(command, "DISBAND") == 0) {
        if (ntok != 2) {
            out_emit(out, err_line("BAD_SYNTAX"));
            return;
        }
        cmd_disband(game, tokens[1], out);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (ntok != 1) {
            out_emit(out, err_line("BAD_SYNTAX"));
            return;
        }
        history_undo(game, out);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        if (ntok != 2 && ntok != 3) {
            out_emit(out, err_line("BAD_SYNTAX"));
            return;
        }
        long long limit = 0;
        if (!parse_non_negative(tokens[1], &limit)) {
            out_emit(out, err_line("BAD_INT"));
            return;
        }
        if (limit == 0) {
            out_emit(out, err_line("BAD_K"));
            return;
        }
        int filtered = ntok == 3;
        const char *terr_name = filtered ? tokens[2] : "";
        rank_units(&game->cur, limit, filtered, terr_name, out);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (ntok != 1) {
            out_emit(out, err_line("BAD_SYNTAX"));
            return;
        }
        stats_report(&game->cur, out);
        return;
    }
    out_emit(out, err_line("UNKNOWN_CMD"));
}

int main(void)
{
    static Game game;
    static char storage[1 << 20];
    static char line[512];
    OutBuf out;
    state_init_empty(&game.cur);
    game.hist.len = 0;
    out_init(&out, storage, 1 << 20);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_ARGS][MAX_TOKEN];
        int ntok = tokenize_line(line, tokens);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (ntok > 1) {
                out_emit(&out, err_line("BAD_SYNTAX"));
                continue;
            }
            break;
        }
        handle_command(&game, tokens, ntok, &out);
    }
    fputs(out.data, stdout);
    return 0;
}
