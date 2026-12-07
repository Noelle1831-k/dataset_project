#include "common.h"

static void route_command(ParsedLine *line, Registry *registry, Journal *journal,
                          Result *result) {
    if (strcmp(line->command, "REGISTER") == 0) {
        ops_register(registry, journal, line, result);
    } else if (strcmp(line->command, "UPDATE") == 0) {
        ops_update(registry, journal, line, result);
    } else if (strcmp(line->command, "REMOVE") == 0) {
        ops_remove(registry, journal, line, result);
    } else if (strcmp(line->command, "PLAY") == 0) {
        ops_play(registry, journal, line, result);
    } else if (strcmp(line->command, "ROLLBACK") == 0) {
        jrn_handle(journal, registry, line, result);
    } else if (strcmp(line->command, "FILTER") == 0) {
        srch_handle_filter(registry, line, result);
    } else if (strcmp(line->command, "LEADERBOARD") == 0) {
        srch_handle_leaderboard(registry, line, result);
    } else {
        result_error(result, ST_SYNTAX);
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char raw[MAX_LINE];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        ParsedLine line;
        Result result;
        memset(&result, 0, sizeof(result));
        const StatusCode parse_status = lex_tokenize(raw, &line);
        if (parse_status != ST_OK) {
            printf("ERR %s\n", status_name(parse_status));
            continue;
        }
        if (line.command[0] == '\0') {
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 ||
            strcmp(line.command, "QUIT") == 0) {
            if (line.field_count > 0) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        route_command(&line, &registry, &journal, &result);
        if (result.ok) {
            printf("%s\n", result.text);
        } else {
            printf("ERR %s\n", status_name(result.status));
        }
    }
    jrn_free(&journal);
    return 0;
}
