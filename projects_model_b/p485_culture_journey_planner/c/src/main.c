#include "common.h"
static void run_command(Registry *registry, Journal *journal, char *command, char **args, int argc)
{
    if (strcmp(command, "REGISTER") == 0) {
        ops_register(registry, journal, args, argc);
    } else if (strcmp(command, "UPDATE") == 0) {
        ops_update(registry, journal, args, argc);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(registry, journal, args, argc);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(registry, journal, args, argc);
    } else if (strcmp(command, "FILTER") == 0) {
        FilterOptions options;
        if (!srch_parse_options(args, argc, &options)) {
            dom_error(ST_BAD_FILTER);
        } else {
            srch_filter(registry, &options);
        }
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        int64_t count = 5;
        if (argc > 1 || (argc == 1 && !lex_parse_i64(args[0], 1, 50, &count))) {
            dom_error(ST_BAD_ARG);
        } else {
            srch_leaderboard(registry, count);
        }
    } else if (strcmp(command, "REPORT") == 0) {
        if (argc != 0) dom_error(ST_BAD_ARG); else met_report(registry);
    } else if (strcmp(command, "INSPECT") == 0) {
        int index = argc == 1 ? reg_find(registry, args[0]) : -1;
        if (argc != 1) {
            dom_error(ST_BAD_ARG);
        } else if (index < 0) {
            dom_error(ST_NOT_FOUND);
        } else {
            char line[256];
            dom_canonical_line(&registry->items[index], line, sizeof(line));
            printf("%s\n", line);
        }
    } else {
        dom_error(ST_UNKNOWN);
    }
}
int main(void)
{
    Registry registry;
    Journal journal;
    char line[MAX_LINE];
    memset(&registry, 0, sizeof(registry));
    jrn_init(&journal);
    jrn_seed(&registry, &journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = lex_split(line, tokens, MAX_TOKENS);
        char *command;
        if (count == 0) continue;
        command = tokens[0];
        lex_upper(command);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        run_command(&registry, &journal, command, tokens + 1, count - 1);
    }
    jrn_free(&journal);
    return 0;
}
