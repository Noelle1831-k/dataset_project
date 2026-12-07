#include "common.h"

static const char *error_text(StatusCode status)
{
    switch (status) {
        case ST_BAD_TYPE: return "BAD_TYPE";
        case ST_BAD_SYNTAX: return "BAD_SYNTAX";
        case ST_RANGE: return "RANGE";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_FUNDS: return "FUNDS";
        case ST_NO_ROSTER: return "NO_ROSTER";
        default: return "BAD_SYNTAX";
    }
}

int main(void)
{
    static Engine engine;
    reg_init(&engine.registry);
    jrn_init(&engine.journal);
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int count = 0;
        StatusCode status = lex_tokenize(line, tokens, &count);
        if (status != ST_OK) {
            printf("ERR %s\n", error_text(status));
            continue;
        }
        if (count == 0) {
            continue;
        }
        const char *command = tokens[0];
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (count != 1) {
                printf("ERR BAD_SYNTAX\n");
                continue;
            }
            return 0;
        }
        char out[OUT_SIZE];
        out[0] = '\0';
        status = ops_dispatch(&engine, command, tokens + 1, count - 1, out);
        if (status == ST_OK) {
            printf("%s\n", out);
        } else {
            printf("ERR %s\n", error_text(status));
        }
    }
    return 0;
}
