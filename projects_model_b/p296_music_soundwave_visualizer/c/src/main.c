#include "common.h"

static const char *status_text(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_RANGE: return "RANGE";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DEPTH: return "ROLLBACK_DEPTH";
        default: return "UNKNOWN";
    }
}

static void print_error(StatusCode status) {
    printf("ERR %s\n", status_text(status));
}

static void handle_filter(const TokenList *tokens, const Registry *reg) {
    Query query;
    StatusCode status = srch_parse_query(tokens, 1, &query);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    Visual *rows = NULL;
    size_t count = 0;
    status = srch_select(reg, &query, &rows, &count);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    printf("FILTER count=%zu\n", count);
    for (size_t index = 0; index < count; ++index) {
        char output[512];
        met_format_row(&rows[index], output, sizeof(output));
        printf("%s\n", output);
    }
    free(rows);
}

static void handle_report(const TokenList *tokens, const Registry *reg) {
    if (tokens->count == 1) {
        if (reg_count(reg) == 0) {
            print_error(ST_EMPTY);
            return;
        }
        met_write_aggregate(reg);
        return;
    }
    KvList values;
    StatusCode status = lex_parse_kv_list(tokens, 1, &values);
    if (status != ST_OK) {
        print_error(status);
        return;
    }
    if (values.count != 1 || strcmp(values.keys[0], "id") != 0) {
        print_error(ST_BAD_ARG);
        return;
    }
    const Track *track = reg_find(reg, values.values[0]);
    if (track == NULL) {
        print_error(ST_NOT_FOUND);
        return;
    }
    Visual row = met_view(track);
    char output[512];
    met_format_track(&row, output, sizeof(output));
    printf("%s\n", output);
}

static bool route(const TokenList *tokens, Registry *reg, Journal *journal) {
    char command[LEX_MAX_TOKEN + 1];
    lex_upper(tokens->items[0], command, sizeof(command));
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (tokens->count != 1) print_error(ST_BAD_ARG);
        return true;
    }
    if (strcmp(command, "REGISTER") == 0) {
        char output[160];
        StatusCode status = ops_register(tokens, reg, journal, output,
                                         sizeof(output));
        if (status == ST_OK) printf("%s\n", output);
        else print_error(status);
        return false;
    }
    if (strcmp(command, "UPDATE") == 0) {
        char output[160];
        StatusCode status = ops_update(tokens, reg, journal, output,
                                       sizeof(output));
        if (status == ST_OK) printf("%s\n", output);
        else print_error(status);
        return false;
    }
    if (strcmp(command, "REMOVE") == 0) {
        char output[160];
        StatusCode status = ops_remove(tokens, reg, journal, output,
                                       sizeof(output));
        if (status == ST_OK) printf("%s\n", output);
        else print_error(status);
        return false;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        char output[160];
        StatusCode status = ops_rollback(tokens, reg, journal, output,
                                         sizeof(output));
        if (status == ST_OK) printf("%s\n", output);
        else print_error(status);
        return false;
    }
    if (strcmp(command, "FILTER") == 0) {
        handle_filter(tokens, reg);
        return false;
    }
    if (strcmp(command, "REPORT") == 0) {
        handle_report(tokens, reg);
        return false;
    }
    print_error(ST_UNKNOWN);
    return false;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
        } else if (length == sizeof(line) - 1) {
            int ch;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {}
            print_error(ST_SYNTAX);
            continue;
        }
        TokenList tokens;
        StatusCode status = lex_split_line(line, &tokens);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (tokens.count == 0) continue;
        if (route(&tokens, &registry, &journal)) break;
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
