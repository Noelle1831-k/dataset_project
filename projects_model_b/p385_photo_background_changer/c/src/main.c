#include "common.h"

static const char * const REPORT_FIELDS[1] = {"id"};

static const char *status_name(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_DUP_ID: return "DUP_ID";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_VERSION: return "VERSION";
        default: return "SYNTAX";
    }
}

static StatusCode handle_report(const ParsedLine *parsed,
                                const Registry *registry) {
    StatusCode status = lex_check_keys(parsed, REPORT_FIELDS, 1);
    if (status != ST_OK) return status;
    const char *photo_id = lex_get(parsed, "id");
    if (photo_id == NULL) {
        char line[RESULT_LINE_CAP];
        met_summary_line(registry, line, sizeof(line));
        puts(line);
        return ST_OK;
    }
    if (!lex_identifier(photo_id)) return ST_BAD_ARG;
    const Photo *photo = reg_get_const(registry, photo_id);
    if (photo == NULL) return ST_NOT_FOUND;
    char line[RESULT_LINE_CAP];
    met_report_line(photo, line, sizeof(line));
    puts(line);
    return ST_OK;
}

static StatusCode dispatch(const ParsedLine *parsed, Registry *registry,
                           Journal *journal, int *stop) {
    *stop = 0;
    const char *command = parsed->command;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (parsed->pair_count > 0) return ST_SYNTAX;
        *stop = 1;
        return ST_OK;
    }
    if (strcmp(command, "REGISTER") == 0 || strcmp(command, "MASK") == 0 ||
        strcmp(command, "REPLACE") == 0 || strcmp(command, "REFINE") == 0 ||
        strcmp(command, "ROLLBACK") == 0) {
        OperationResult result = {ST_OK, {{0}}, 0};
        StatusCode status;
        if (strcmp(command, "REGISTER") == 0) {
            status = ops_register(registry, journal, parsed, &result);
        } else if (strcmp(command, "MASK") == 0) {
            status = ops_mask(registry, journal, parsed, &result);
        } else if (strcmp(command, "REPLACE") == 0) {
            status = ops_replace(registry, journal, parsed, &result);
        } else if (strcmp(command, "REFINE") == 0) {
            status = ops_refine(registry, journal, parsed, &result);
        } else {
            status = ops_rollback(registry, journal, parsed, &result);
        }
        if (status != ST_OK) return status;
        for (int index = 0; index < result.line_count; ++index) {
            puts(result.lines[index]);
        }
        return ST_OK;
    }
    if (strcmp(command, "FILTER") == 0) {
        Photo rows[MAX_PHOTOS];
        char row_buffer[256];
        int64_t match_count = 0;
        int row_count = 0;
        StatusCode status = srch_filter(registry, parsed, &match_count, rows,
                                        MAX_PHOTOS, &row_count);
        if (status != ST_OK) return status;
        printf("OK FILTER count=%" PRId64 "\n", match_count);
        for (int index = 0; index < row_count; ++index) {
            srch_row_line(&rows[index], row_buffer, sizeof(row_buffer));
            puts(row_buffer);
        }
        return ST_OK;
    }
    if (strcmp(command, "REPORT") == 0) {
        return handle_report(parsed, registry);
    }
    return ST_SYNTAX;
}

int main(void) {
    Registry registry = {{0}, 0};
    Journal journal = {0};
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (lex_blank(line)) continue;
        ParsedLine parsed;
        StatusCode status = lex_tokenize(line, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        int stop = 0;
        status = dispatch(&parsed, &registry, &journal, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        if (stop) break;
    }
    jrn_free(&journal);
    return 0;
}
