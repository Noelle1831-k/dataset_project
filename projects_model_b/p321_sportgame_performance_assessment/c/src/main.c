#include "common.h"

static StatusCode route_command(Registry *registry, Journal *journal,
                                const char *command, const Args *args)
{
    if (strcmp(command, "FILTER") == 0) {
        return srch_filter(registry, args);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return srch_leaderboard(registry, args);
    }
    if (strcmp(command, "REPORT") == 0) {
        return met_report(registry, args);
    }
    return ops_handle(registry, journal, command, args);
}

int main(void)
{
    static Registry registry;
    static Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[1024];
    bool stop = false;
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        lex_split(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        char command[LEX_MAX_TOKEN];
        lex_command(&tokens, command, sizeof(command));
        Args args;
        lex_parse_args(&tokens, 1, &args);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (tokens.count == 1) {
                stop = true;
            } else {
                printf("ERR SYNTAX\n");
            }
            continue;
        }
        StatusCode status = route_command(&registry, &journal, command, &args);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
        }
    }
    jrn_free(&journal);
    return 0;
}
