#include "common.h"

int main(void) {
    Engine engine;
    ops_init(&engine);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        lex_split(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        Result result;
        result.count = 0;
        result.stop = false;
        ops_handle(&engine, &tokens, &result);
        for (int idx = 0; idx < result.count; idx += 1) {
            fputs(result.lines[idx], stdout);
            fputc('\n', stdout);
        }
        if (result.stop) {
            break;
        }
    }
    ops_free(&engine);
    return 0;
}
