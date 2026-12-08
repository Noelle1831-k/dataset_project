#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[INPUT_LINE_MAX];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
        int ntokens = lex_tokenize(line, tokens, LEX_MAX_TOKENS);
        if (ntokens == 0) {
            continue;
        }
        char command[LEX_TOKEN_MAX];
        snprintf(command, sizeof(command), "%s", tokens[0]);
        for (char *cursor = command; *cursor != '\0'; cursor++) {
            *cursor = (char)toupper((unsigned char)*cursor);
        }
        OutBuffer out;
        out.count = 0;
        bool stop = false;
        ops_handle(&registry, &journal, command, tokens + 1, ntokens - 1, &out, &stop);
        for (int index = 0; index < out.count; index++) {
            puts(out.lines[index]);
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
