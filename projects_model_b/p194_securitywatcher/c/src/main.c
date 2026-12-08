#include "common.h"

static const char *const kRegisterFields[] = {"id", "name", "kind", "risk"};
static const char *const kUpdateFields[] = {"id", "risk", "status", "name"};
static const char *const kIdField[] = {"id"};
static const char *const kCountField[] = {"count"};
static const char *const kFilterFields[] = {
    "status", "kind", "min_risk", "max_risk", "sort", "order", "limit"
};
static const char *const kNoFields[] = {NULL};

static bool main_is_blank(const char *line) {
    size_t index;
    for (index = 0; line[index] != '\0'; ++index) {
        if (line[index] != ' ' && line[index] != '\t' &&
            line[index] != '\r' && line[index] != '\n') {
            return false;
        }
    }
    return true;
}

static void main_print_line(const char *line) {
    printf("%s\n", line);
}

static void main_print_rows(Registry *registry, const SearchSpec *spec) {
    static Entity rows[SW_MAX_ENTITIES];
    int count = srch_select(registry, spec, rows, SW_MAX_ENTITIES);
    met_print_rows(rows, count);
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine;
    TokenList tokens;
    FieldList fields;
    char raw[8192];
    char line[512];
    const char *error = NULL;
    const char *command;
    StatusCode status;
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        if (main_is_blank(raw)) {
            continue;
        }
        status = lex_split_line(raw, &tokens, &error);
        if (status != ST_OK) {
            snprintf(line, sizeof(line), "ERR %s", error);
            main_print_line(line);
            continue;
        }
        command = tokens.items[0].text;
        if (strcmp(command, "REGISTER") == 0) {
            status = lex_parse_fields(&tokens, 1, &fields, kRegisterFields, 4,
                                      &error);
        } else if (strcmp(command, "UPDATE") == 0) {
            status = lex_parse_fields(&tokens, 1, &fields, kUpdateFields, 4,
                                      &error);
        } else if (strcmp(command, "QUARANTINE") == 0) {
            status = lex_parse_fields(&tokens, 1, &fields, kIdField, 1, &error);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            status = lex_parse_fields(&tokens, 1, &fields, kCountField, 1,
                                      &error);
        } else if (strcmp(command, "FILTER") == 0) {
            status = lex_parse_fields(&tokens, 1, &fields, kFilterFields, 7,
                                      &error);
        } else if (strcmp(command, "REPORT") == 0 ||
                   strcmp(command, "EXIT") == 0 ||
                   strcmp(command, "QUIT") == 0) {
            status = lex_parse_fields(&tokens, 1, &fields, kNoFields, 0,
                                      &error);
        } else {
            main_print_line("ERR UNKNOWN_COMMAND");
            continue;
        }
        if (status != ST_OK) {
            snprintf(line, sizeof(line), "ERR %s", error);
            main_print_line(line);
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "FILTER") == 0) {
            SearchSpec spec;
            status = srch_parse_filters(&fields, &spec, &error);
            if (status != ST_OK) {
                snprintf(line, sizeof(line), "ERR %s", error);
                main_print_line(line);
                continue;
            }
            main_print_rows(&registry, &spec);
            continue;
        } else if (strcmp(command, "REPORT") == 0) {
            Summary summary = met_collect(registry.items, registry.count);
            met_format_report(&summary, line, sizeof(line));
            main_print_line(line);
            continue;
        } else if (strcmp(command, "REGISTER") == 0) {
            status = ops_register(&engine, &fields, line, sizeof(line), &error);
        } else if (strcmp(command, "UPDATE") == 0) {
            status = ops_update(&engine, &fields, line, sizeof(line), &error);
        } else if (strcmp(command, "QUARANTINE") == 0) {
            status = ops_quarantine(&engine, &fields, line, sizeof(line),
                                    &error);
        } else {
            status = ops_rollback(&engine, &fields, line, sizeof(line),
                                  &error);
        }
        if (status != ST_OK) {
            snprintf(line, sizeof(line), "ERR %s", error);
        }
        main_print_line(line);
    }
    return 0;
}
