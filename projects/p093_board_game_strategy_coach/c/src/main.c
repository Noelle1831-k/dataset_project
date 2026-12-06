#include "app.h"

void out_add(Out *out, const char *text) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    snprintf(out->lines[out->count], MAX_OUT_TEXT, "%s", text);
    out->count += 1;
}

void out_format(Out *out, const char *format, ...) {
    va_list args;
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_start(args, format);
    vsnprintf(out->lines[out->count], MAX_OUT_TEXT, format, args);
    va_end(args);
    out->count += 1;
}

static void dispatch(Game *game, char *tokens[], int ntok, Out *out) {
    upper_token(tokens[0]);
    if (strcmp(tokens[0], "INIT") == 0) {
        cmd_init(game, tokens, ntok, out);
    } else if (strcmp(tokens[0], "SET") == 0) {
        cmd_set(game, tokens, ntok, out);
    } else if (strcmp(tokens[0], "MOVE") == 0) {
        cmd_move(game, tokens, ntok, out);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        cmd_undo(game, tokens, ntok, out);
    } else if (strcmp(tokens[0], "EVAL") == 0) {
        cmd_eval(game, tokens, ntok, out);
    } else if (strcmp(tokens[0], "STATE") == 0) {
        cmd_state(game, tokens, ntok, out);
    } else if (strcmp(tokens[0], "QUERY") == 0) {
        cmd_query(game, tokens, ntok, out);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        cmd_stats(game, tokens, ntok, out);
    } else {
        out_add(out, "ERR UNKNOWN_CMD");
    }
}

int main(void) {
    Game game;
    char line[MAX_LINE];
    game_reset(&game);
    while (fgets(line, MAX_LINE, stdin) != NULL) {
        Out out;
        char *tokens[MAX_TOKENS];
        int ntok;
        int index;
        out.count = 0;
        ntok = split_line(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0 || strcmp(tokens[0], "quit") == 0) {
            break;
        }
        dispatch(&game, tokens, ntok, &out);
        for (index = 0; index < out.count; index += 1) {
            printf("%s\n", out.lines[index]);
        }
    }
    return 0;
}
