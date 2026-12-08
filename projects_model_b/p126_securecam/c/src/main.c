#include "common.h"

int main(void) {
    OpsEngine engine;
    char line[4096];

    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        OutBuf out;
        char command[16];
        size_t length = strlen(line);
        int index = 0;

        while (length > 0 &&
               (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[length - 1] = '\0';
            length -= 1;
        }
        lex_split(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        lex_upper(tokens.tokens[0], command, sizeof(command));
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        out_reset(&out);
        if (tokens.overflow) {
            out_add(&out, "ERR ARG_COUNT");
        } else {
            ops_dispatch(&engine, command, tokens.count - 1,
                         &tokens.tokens[1], &out);
        }
        for (index = 0; index < out.count; index += 1) {
            printf("%s\n", out.lines[index]);
        }
    }
    ops_free(&engine);
    return 0;
}
