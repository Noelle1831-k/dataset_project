#include "common.h"

static const char *error_code(StatusCode status)
{
    switch (status) {
        case ST_BAD_ARG:
            return "ARG";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_RANGE:
            return "RANGE";
        case ST_STATE:
            return "STATE";
        case ST_EXISTS:
            return "EXISTS";
        default:
            return "SYNTAX";
    }
}

int main(void)
{
    Registry registry;
    Journal journal;
    ParsedLine line;
    char raw[MAX_LINE];
    char output[MAX_TEXT];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        StatusCode status = lex_parse(raw, &line);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", error_code(status));
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 ||
            strcmp(line.command, "QUIT") == 0) {
            printf("BYE\n");
            break;
        }
        status = ops_execute(&registry, &journal, &line, output, sizeof(output));
        if (status == ST_OK) {
            printf("%s\n", output);
        } else {
            printf("ERR %s\n", error_code(status));
        }
    }
    return 0;
}
