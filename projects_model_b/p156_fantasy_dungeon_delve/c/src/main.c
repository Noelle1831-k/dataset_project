#include "common.h"

static void main_dispatch(Engine *engine, const TokenList *tokens, const char *command,
                          OutBuf *out) {
    if (strcmp(command, "INIT") == 0) {
        ops_do_init(engine, tokens, out);
    } else if (strcmp(command, "PLACE") == 0) {
        ops_do_place(engine, tokens, out);
    } else if (strcmp(command, "DELVE") == 0) {
        ops_do_delve(engine, tokens, out);
    } else if (strcmp(command, "UNDO") == 0) {
        ops_do_undo(engine, tokens, out);
    } else if (strcmp(command, "EVAL") == 0) {
        ops_do_eval(engine, tokens, out);
    } else if (strcmp(command, "QUERY") == 0) {
        ops_do_query(engine, tokens, out);
    } else if (strcmp(command, "STATS") == 0) {
        ops_do_stats(engine, tokens, out);
    } else {
        ob_line(out, "ERR UNKNOWN_CMD");
    }
}

int main(void) {
    Engine engine;
    char source[SRC_CAP];
    ops_boot(&engine);
    while (fgets(source, (int)sizeof(source), stdin) != NULL) {
        TokenList tokens;
        OutBuf out;
        char command[NAME_CAP];
        if (lex_split(source, &tokens) == 0) {
            continue;
        }
        lex_upper_copy(tokens.items[0], command, NAME_CAP);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        ob_init(&out);
        main_dispatch(&engine, &tokens, command, &out);
        fputs(out.text, stdout);
    }
    ops_shutdown(&engine);
    return 0;
}
