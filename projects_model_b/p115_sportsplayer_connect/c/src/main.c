#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[512];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        Output output;
        out_init(&output);
        bool stop = false;
        int status = ops_execute(&registry, &journal, tokens, count, &output, &stop);
        if (status < 0) {
            out_add(&output, "ERR SYNTAX");
        }
        for (int i = 0; i < output.count; i += 1) {
            fputs(output.lines[i], stdout);
            fputc('\n', stdout);
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
