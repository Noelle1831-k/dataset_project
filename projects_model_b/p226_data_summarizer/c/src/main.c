#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s\n", lex_status_name(status));
}

int main(void) {
    static Registry registry;
    static Journal journal;
    char line[512];
    char output[256];
    reg_init(&registry);
    memset(&journal, 0, sizeof(journal));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Lexed lexed;
        StatusCode status;
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            print_error(ST_SYNTAX);
            continue;
        }
        status = lex_line(line, &lexed);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (lexed.blank) continue;
        if (lexed.exit) {
            if (lexed.command.argc > 0) {
                print_error(ST_SYNTAX);
                continue;
            }
            break;
        }
        if (strcmp(lexed.command.cmd, "FILTER") == 0) {
            status = srch_filter(&registry, &lexed.command);
        } else if (strcmp(lexed.command.cmd, "SUMMARY") == 0) {
            status = met_summary(&registry, &lexed.command);
        } else if (strcmp(lexed.command.cmd, "LEADERBOARD") == 0) {
            status = srch_leaderboard(&registry, &lexed.command);
        } else {
            status = ops_handle(&registry, &journal, &lexed.command, output, sizeof(output));
            if (status == ST_OK) printf("%s\n", output);
        }
        if (status != ST_OK) print_error(status);
    }
    return 0;
}
