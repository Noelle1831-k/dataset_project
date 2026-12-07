#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    char line[LINE_MAX_LEN];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char command[32];
        char error[256] = "";
        Fields fields;
        StatusCode parsed;
        bool ok = false;
        parsed = lex_parse_line(line, command, sizeof(command), &fields,
                                error, sizeof(error));
        if (parsed == ST_EMPTY) {
            continue;
        }
        if (parsed != ST_OK) {
            printf("%s\n", error);
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            return 0;
        }
        if (strcmp(command, "REGISTER") == 0) {
            ok = ops_register(&registry, &journal, &fields, error, sizeof(error));
        } else if (strcmp(command, "UPDATE") == 0) {
            ok = ops_update(&registry, &journal, &fields, error, sizeof(error));
        } else if (strcmp(command, "START") == 0) {
            ok = ops_start(&registry, &journal, &fields, error, sizeof(error));
        } else if (strcmp(command, "COMPLETE") == 0) {
            ok = ops_complete(&registry, &journal, &fields, error, sizeof(error));
        } else if (strcmp(command, "REMOVE") == 0) {
            ok = ops_remove(&registry, &journal, &fields, error, sizeof(error));
        } else if (strcmp(command, "FILTER") == 0) {
            ok = ops_filter(&registry, &fields, error, sizeof(error));
        } else if (strcmp(command, "REPORT") == 0) {
            ok = ops_report(&registry, &fields, error, sizeof(error));
        } else if (strcmp(command, "ROLLBACK") == 0) {
            ok = ops_rollback(&registry, &journal, &fields, error, sizeof(error));
        } else {
            printf("ERR UNKNOWN command=%s\n", command);
            continue;
        }
        if (!ok) {
            printf("%s\n", error);
        }
    }
    return 0;
}
