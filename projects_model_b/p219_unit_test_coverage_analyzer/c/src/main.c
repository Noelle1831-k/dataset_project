#include "common.h"

int main(void) {
    OperationEngine engine;
    char line[4096];
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        LineList out;
        ErrorCode err;
        bool stop = false;
        size_t index;
        lex_split(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        out_init(&out);
        err_set(&err, "INTERNAL");
        if (!ops_execute(&engine, &tokens, &out, &stop, &err)) {
            printf("ERR %s\n", err.code);
        } else {
            for (index = 0; index < out.len; ++index) {
                printf("%s\n", out.items[index]);
            }
        }
        out_free(&out);
        if (stop) {
            break;
        }
    }
    ops_free(&engine);
    return 0;
}
