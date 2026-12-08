#include "common.h"

static void print_status(StatusCode status) {
    printf("ERR %s\n", status_text(status));
}

static void uppercase(char *text) {
    int i;
    for (i = 0; text[i] != '\0'; i++) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}

static void emit_operation(StatusCode status, const char *line) {
    if (status == ST_OK) {
        printf("%s\n", line);
    } else {
        print_status(status);
    }
}

static void route(const TokenRow *tokens, int count, Registry *registry,
                  JournalLog *journal, const char *command) {
    const TokenRow *args = tokens + 1;
    int n = count - 1;
    char line[LINE_CAP];
    StatusCode status;
    if (strcmp(command, "CREATE") == 0 || strcmp(command, "UPDATE") == 0
        || strcmp(command, "REMOVE") == 0 || strcmp(command, "RENDER") == 0) {
        if (strcmp(command, "CREATE") == 0) {
            status = ops_create(registry, args, n, line, sizeof(line));
        } else if (strcmp(command, "UPDATE") == 0) {
            status = ops_update(registry, args, n, line, sizeof(line));
        } else if (strcmp(command, "REMOVE") == 0) {
            status = ops_remove(registry, args, n, line, sizeof(line));
        } else {
            status = ops_render(registry, args, n, line, sizeof(line));
        }
        if (status == ST_OK) {
            jrn_record(journal, command, registry);
        }
        emit_operation(status, line);
        return;
    }
    if (strcmp(command, "FILTER") == 0) {
        static OutputLine lines[MAX_ENTITIES];
        int line_count = 0;
        status = srch_filter(registry, args, n, lines, MAX_ENTITIES, &line_count);
        if (status == ST_OK) {
            int i;
            for (i = 0; i < line_count; i++) printf("%s\n", lines[i]);
        } else {
            print_status(status);
        }
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        static OutputLine lines[MAX_ENTITIES];
        int line_count = 0;
        status = srch_leaderboard(registry, args, n, lines, MAX_ENTITIES, &line_count);
        if (status == ST_OK) {
            int i;
            for (i = 0; i < line_count; i++) printf("%s\n", lines[i]);
        } else {
            print_status(status);
        }
    } else if (strcmp(command, "REPORT") == 0) {
        if (n == 0) {
            if (met_summary_line(registry, line, sizeof(line))) {
                printf("%s\n", line);
            } else {
                printf("ERR EMPTY\n");
            }
        } else if (n == 1 && lex_valid_identifier(args[0])) {
            const Entity *entity = reg_find_const(registry, args[0]);
            if (entity == NULL) {
                printf("ERR NOT_FOUND\n");
            } else {
                met_project_line(entity, line, sizeof(line));
                printf("%s\n", line);
            }
        } else {
            printf("ERR ARG\n");
        }
    } else if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps;
        int remaining = 0;
        if (n != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!lex_parse_int(args[0], &steps)) {
            printf("ERR ARG\n");
            return;
        }
        if (steps < INT_MIN || steps > INT_MAX) {
            printf("%s\n", jrn_history(journal) == 0 ? "ERR EMPTY" : "ERR ARG");
            return;
        }
        status = jrn_rollback(journal, registry, (int)steps, &remaining);
        if (status == ST_OK) {
            printf("OK ROLLBACK steps=%" PRId64 " remaining=%d\n", steps, remaining);
        } else {
            print_status(status);
        }
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void) {
    Registry registry;
    JournalLog journal;
    char raw[600];
    reg_init(&registry);
    if (!jrn_init(&journal, &registry)) {
        printf("ERR STATE\n");
        return 1;
    }
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine parsed = lex_split_line(raw);
        char command[TOKEN_CAP];
        if (!parsed.ok) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (parsed.count == 0) {
            continue;
        }
        snprintf(command, sizeof(command), "%s", parsed.tokens[0]);
        uppercase(command);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        route(parsed.tokens, parsed.count, &registry, &journal, command);
    }
    jrn_free(&journal);
    return 0;
}
