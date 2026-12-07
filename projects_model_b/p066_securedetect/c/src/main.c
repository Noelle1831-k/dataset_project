#include "common.h"

int main(void) {
    Registry registry;
    JournalLog journal;
    reg_init(&registry);
    jrn_init(&journal);
    if (journal.snapshots == NULL) {
        return 0;
    }
    char input[4096];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        ParsedLine line;
        const char *err = "SYNTAX";
        StatusCode parsed = lex_tokenize(input, &line, &err);
        if (parsed == ST_EMPTY) {
            continue;
        }
        if (parsed != ST_OK) {
            printf("ERR %s\n", err);
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            break;
        }
        Response response;
        resp_reset(&response);
        StatusCode status = ops_dispatch(&registry, &journal, &line, &response, &err);
        if (status != ST_OK) {
            printf("ERR %s\n", err);
            continue;
        }
        for (int index = 0; index < response.count; index += 1) {
            printf("%s\n", response.lines[index]);
        }
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
