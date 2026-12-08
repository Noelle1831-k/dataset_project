#include "common.h"

static bool blank_line(const char *line) {
    size_t length = strlen(line);
    return strspn(line, " \t\r\n") == length;
}

int main(void) {
    Registry registry;
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    if (journal == NULL) {
        return 1;
    }
    reg_init(&registry);
    jrn_init(journal);
    Ops ops;
    ops_init(&ops, &registry, journal);
    ParsedLine line;
    char input[4096];
    char output[OUTPUT_CAP];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        if (blank_line(input)) continue;
        if (!lex_parse_line(input, &line)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        lex_upper(line.tokens[0]);
        char *command = line.tokens[0];
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (line.count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        if (strcmp(command, "REGISTER") == 0) {
            ops_register(&ops, &line, output);
        } else if (strcmp(command, "TRAIN") == 0) {
            ops_train(&ops, &line, output);
        } else if (strcmp(command, "REMOVE") == 0) {
            ops_remove(&ops, &line, output);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            ops_rollback(&ops, &line, output);
        } else if (strcmp(command, "FILTER") == 0) {
            srch_filter(&registry, &line, output);
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            srch_leaderboard(&registry, &line, output);
        } else if (strcmp(command, "REPORT") == 0 && line.count == 1) {
            met_report(&registry, output);
        } else if (strcmp(command, "REPORT") == 0) {
            strcpy(output, "ERR SYNTAX");
        } else {
            strcpy(output, "ERR COMMAND");
        }
        printf("%s\n", output);
    }
    free(journal);
    return 0;
}
