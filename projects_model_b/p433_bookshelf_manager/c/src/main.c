#include "common.h"

static bool is_command(const char *name) {
    return strcmp(name, "REGISTER") == 0 || strcmp(name, "UPDATE") == 0 ||
           strcmp(name, "REMOVE") == 0 || strcmp(name, "FILTER") == 0 ||
           strcmp(name, "LEADERBOARD") == 0 || strcmp(name, "REPORT") == 0 ||
           strcmp(name, "ROLLBACK") == 0;
}

static void print_rows(const LineBuffer *buffer) {
    size_t index;
    for (index = 0; index < buffer->count; ++index) {
        printf("%s\n", buffer->rows[index]);
    }
}

static bool route(const TokenList *tokens, Registry *registry, Journal *journal,
                  OperationEngine *engine) {
    char command[64];
    const char *error;
    size_t index;
    if (tokens->count == 0) return false;
    if (strlen(tokens->items[0]) >= sizeof(command)) {
        printf("ERR SYNTAX\n");
        return false;
    }
    strcpy(command, tokens->items[0]);
    for (index = 0; command[index] != '\0'; ++index) {
        command[index] = (char)toupper((unsigned char)command[index]);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) return true;
    if (!is_command(command)) {
        printf("ERR SYNTAX\n");
        return false;
    }
    if (strcmp(command, "REPORT") == 0) {
        LineBuffer report;
        lb_init(&report);
        if (tokens->count != 1) {
            printf("ERR ARG\n");
        } else {
            error = met_report(registry, ops_counters(engine), &report);
            if (error != NULL) {
                printf("%s\n", error);
            } else {
                print_rows(&report);
            }
        }
        lb_free(&report);
        return false;
    }
    {
        TokenList args;
        Decoded decoded;
        args.items = tokens->items + 1;
        args.count = tokens->count - 1;
        decoded = lex_parse_kv(&args);
        if (!decoded.ok) {
            printf("%s\n", decoded.error);
            return false;
        }
        if (strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0 ||
            strcmp(command, "REMOVE") == 0) {
            char response[128];
            if (strcmp(command, "REGISTER") == 0) {
                ops_register(engine, &decoded.fields, response, sizeof(response));
            } else if (strcmp(command, "UPDATE") == 0) {
                ops_update(engine, &decoded.fields, response, sizeof(response));
            } else {
                ops_remove(engine, &decoded.fields, response, sizeof(response));
            }
            printf("%s\n", response);
        } else if (strcmp(command, "FILTER") == 0 || strcmp(command, "LEADERBOARD") == 0) {
            size_t count = 0;
            Book *books = reg_all(registry, &count);
            LineBuffer rows;
            lb_init(&rows);
            error = strcmp(command, "FILTER") == 0
                    ? srch_filter(books, count, &decoded.fields, &rows)
                    : srch_leaderboard(books, count, &decoded.fields, &rows);
            if (error != NULL) {
                printf("%s\n", error);
            } else {
                printf("%s %zu\n", strcmp(command, "FILTER") == 0 ? "FILTER" : "LEADERBOARD",
                       rows.count);
                print_rows(&rows);
            }
            lb_free(&rows);
            free(books);
        } else {
            const Field *steps_field = fld_get_const(&decoded.fields, "steps");
            NumResult steps = lex_parse_int(steps_field == NULL ? "" : steps_field->value, 1, 100);
            if (steps.status != ST_OK) {
                printf("%s\n", steps.status == ST_BAD_ARG ? "ERR ARG" : "ERR RANGE");
            } else if (decoded.fields.count != 1) {
                printf("ERR ARG\n");
            } else {
                int applied = jrn_rollback(journal, steps.value, registry);
                if (applied == 0) {
                    printf("ERR EMPTY\n");
                } else {
                    printf("OK ROLLBACK %d\n", applied);
                }
            }
        }
    }
    return false;
}

int main(void) {
    char line[4096];
    Registry *registry = reg_create();
    Journal *journal = jrn_create(1000);
    OperationEngine *engine;
    if (registry == NULL || journal == NULL) {
        return 1;
    }
    engine = ops_create(registry, journal);
    if (engine == NULL) {
        reg_free(registry);
        jrn_free(journal);
        return 1;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens = lex_tokenize(line);
        bool stop = route(&tokens, registry, journal, engine);
        lex_free_tokens(&tokens);
        if (stop) break;
    }
    ops_free(engine);
    jrn_free(journal);
    reg_free(registry);
    return 0;
}
