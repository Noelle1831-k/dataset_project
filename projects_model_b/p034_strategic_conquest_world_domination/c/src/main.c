#include "common.h"

static void dispatch(GameState *state, Journal *journal, const Command *cmd,
                     OpResult *out)
{
    if (strcmp(cmd->verb, "INIT") == 0) {
        ops_init(state, journal, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "RECRUIT") == 0) {
        ops_recruit(state, journal, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "MARCH") == 0) {
        ops_march(state, journal, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "FORTIFY") == 0) {
        ops_fortify(state, journal, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "TICK") == 0) {
        ops_tick(state, journal, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "ROLLBACK") == 0) {
        ops_rollback(state, journal, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "INSPECT") == 0) {
        ops_inspect(state, journal, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "FILTER") == 0) {
        srch_filter(&state->registry, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "LEADERBOARD") == 0) {
        srch_leaderboard(&state->registry, cmd, out);
        return;
    }
    if (strcmp(cmd->verb, "REPORT") == 0) {
        char line[OUT_CAP];
        if (!state->initialized) {
            op_set_err(out, "NOT_INIT");
            return;
        }
        met_render_report(state, line, sizeof line);
        op_set_ok(out, line);
        return;
    }
    op_set_err(out, "UNKNOWN_CMD");
}

int main(void)
{
    static Journal journal;
    GameState state;
    char line[600];
    memset(&state, 0, sizeof state);
    jrn_init(&journal);
    while (fgets(line, sizeof line, stdin) != NULL) {
        Command cmd;
        char code[32];
        StatusCode status = lex_parse(line, &cmd, code, sizeof code);
        OpResult result;
        int index;
        if (status == ST_EMPTY) continue;
        if (status != ST_OK) {
            printf("ERR %s\n", code);
            continue;
        }
        if (strcmp(cmd.verb, "EXIT") == 0 || strcmp(cmd.verb, "QUIT") == 0) {
            printf("BYE\n");
            break;
        }
        result.status = ST_OK;
        result.code[0] = '\0';
        result.nlines = 0;
        dispatch(&state, &journal, &cmd, &result);
        if (result.status == ST_OK) {
            for (index = 0; index < result.nlines; ++index) {
                printf("%s\n", result.lines[index]);
            }
        } else {
            printf("ERR %s\n", result.code);
        }
    }
    return 0;
}
