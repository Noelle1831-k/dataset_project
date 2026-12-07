#include "common.h"

static Registry registry;
static Reply reply;

int main(void) {
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        lex_parse_line(line, &parsed);
        if (parsed.error[0] != '\0') {
            if (strcmp(parsed.error, "EMPTY") != 0) {
                printf("ERR %s\n", parsed.error);
            }
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0) {
            return 0;
        }
        ops_reset(&reply);
        ops_dispatch(&registry, &parsed, &reply);
        for (int index = 0; index < reply.line_count; index++) {
            printf("%s\n", reply.lines[index]);
        }
        if (reply.stop) {
            return 0;
        }
    }
    return 0;
}
