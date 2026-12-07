#include "common.h"

static char *arena_trim(char *text) {
    char *begin = text;
    char *end;
    while (*begin == ' ' || *begin == '\t' || *begin == '\r' ||
           *begin == '\n' || *begin == '\f' || *begin == '\v') {
        begin += 1;
    }
    end = begin + strlen(begin);
    while (end > begin) {
        char ch = end[-1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n' &&
            ch != '\f' && ch != '\v') {
            break;
        }
        end -= 1;
    }
    *end = '\0';
    return begin;
}

static void arena_print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void arena_print_operations(const OpsResult *result) {
    if (result->ok) {
        printf("%s\n", result->line);
    } else {
        arena_print_error(result->code);
    }
}

static void arena_print_query(const QueryResult *result) {
    int index;
    if (!result->ok) {
        arena_print_error(result->code);
        return;
    }
    for (index = 0; index < result->nlines; ++index) {
        printf("%s\n", result->lines[index]);
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char buffer[300];
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char *newline = strchr(buffer, '\n');
        char *line;
        ParsedLine parsed;
        int status;
        if (newline != NULL) {
            *newline = '\0';
        } else if (!feof(stdin)) {
            int ch;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {
                /* Drain an overlong physical line as one syntax failure. */
            }
            arena_print_error("SYNTAX");
            continue;
        }
        line = arena_trim(buffer);
        if (line[0] == '\0') {
            continue;
        }
        status = lex_parse_line(line, &parsed);
        if (status < 0) {
            arena_print_error("SYNTAX");
            continue;
        }
        if (status == 0) {
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.nopts > 0) {
                arena_print_error("ARG");
                continue;
            }
            break;
        }
        if (strcmp(parsed.command, "REGISTER") == 0) {
            OpsResult result;
            ops_register(&engine, &parsed, &result);
            arena_print_operations(&result);
        } else if (strcmp(parsed.command, "ACT") == 0) {
            OpsResult result;
            ops_act(&engine, &parsed, &result);
            arena_print_operations(&result);
        } else if (strcmp(parsed.command, "UPGRADE") == 0) {
            OpsResult result;
            ops_upgrade(&engine, &parsed, &result);
            arena_print_operations(&result);
        } else if (strcmp(parsed.command, "ROLLBACK") == 0) {
            OpsResult result;
            ops_rollback(&engine, &parsed, &result);
            arena_print_operations(&result);
        } else if (strcmp(parsed.command, "FILTER") == 0) {
            QueryResult result;
            srch_filter(&registry, &parsed, &result);
            arena_print_query(&result);
        } else if (strcmp(parsed.command, "LEADERBOARD") == 0) {
            QueryResult result;
            srch_leaderboard(&registry, &parsed, &result);
            arena_print_query(&result);
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            char report[256];
            if (parsed.nopts > 0) {
                arena_print_error("ARG");
                continue;
            }
            met_report(&registry, engine.tick, report, sizeof(report));
            printf("%s\n", report);
        } else {
            arena_print_error("SYNTAX");
        }
    }
    jrn_free(&journal);
    return 0;
}
