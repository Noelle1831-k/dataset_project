#include "common.h"

static bool dispatch(const LexCommand *command, Registry *registry,
                     Journal *journal, Error *error) {
    char line[512];
    char ident[DC_ID_MAX + 1];
    const char *text;
    if (strcmp(command->verb, "REGISTER") == 0) {
        static const char *const allowed[] = {"id", "name", "group"};
        char name[DC_NAME_MAX + 1];
        char group_text[2] = {'X', '\0'};
        if (!lex_reject_unknown(command, allowed, 3, error)) return false;
        if (!lex_required(command, "id", &text, error)) return false;
        if (!lex_id(text, ident, error)) return false;
        if (!lex_required(command, "name", &text, error)) return false;
        if (!lex_name(text, name, error)) return false;
        text = lex_get(command, "group");
        if (text != NULL && !lex_group(text, &group_text[0], error)) return false;
        if (!ops_register(registry, journal, ident, name, group_text,
                          line, sizeof(line), error)) return false;
        printf("%s\n", line);
        return true;
    }
    if (strcmp(command->verb, "APPEND") == 0) {
        static const char *const allowed[] = {"id", "value"};
        int64_t value;
        if (!lex_reject_unknown(command, allowed, 2, error)) return false;
        if (!lex_required(command, "id", &text, error)) return false;
        if (!lex_id(text, ident, error)) return false;
        if (!lex_required(command, "value", &text, error)) return false;
        if (!lex_decode_int(text, -1000, 1000, &value, error)) return false;
        if (!ops_append(registry, journal, ident, value,
                        line, sizeof(line), error)) return false;
        printf("%s\n", line);
        return true;
    }
    if (strcmp(command->verb, "UPDATE") == 0) {
        static const char *const allowed[] = {"id", "index", "value"};
        int64_t index;
        int64_t value;
        if (!lex_reject_unknown(command, allowed, 3, error)) return false;
        if (!lex_required(command, "id", &text, error)) return false;
        if (!lex_id(text, ident, error)) return false;
        if (!lex_required(command, "index", &text, error)) return false;
        if (!lex_decode_int(text, 0, 63, &index, error)) return false;
        if (!lex_required(command, "value", &text, error)) return false;
        if (!lex_decode_int(text, -1000, 1000, &value, error)) return false;
        if (!ops_update(registry, journal, ident, index, value,
                        line, sizeof(line), error)) return false;
        printf("%s\n", line);
        return true;
    }
    if (strcmp(command->verb, "REMOVE") == 0) {
        static const char *const allowed[] = {"id"};
        if (!lex_reject_unknown(command, allowed, 1, error)) return false;
        if (!lex_required(command, "id", &text, error)) return false;
        if (!lex_id(text, ident, error)) return false;
        if (!ops_remove(registry, journal, ident,
                        line, sizeof(line), error)) return false;
        printf("%s\n", line);
        return true;
    }
    if (strcmp(command->verb, "ROLLBACK") == 0) {
        static const char *const allowed[] = {"steps"};
        int64_t steps;
        if (!lex_reject_unknown(command, allowed, 1, error)) return false;
        if (!lex_optional_int(command, "steps", 1, 1, 8, &steps, error)) return false;
        if (!ops_rollback(registry, journal, steps,
                          line, sizeof(line), error)) return false;
        printf("%s\n", line);
        return true;
    }
    if (strcmp(command->verb, "CORRELATE") == 0) {
        static const char *const allowed[] = {"a", "b", "method"};
        Series *left;
        Series *right;
        char method[16];
        int64_t coeff;
        if (!lex_reject_unknown(command, allowed, 3, error)) return false;
        if (!lex_required(command, "a", &text, error)) return false;
        if (!lex_id(text, ident, error)) return false;
        left = reg_find(registry, ident);
        if (!lex_required(command, "b", &text, error)) return false;
        if (!lex_id(text, ident, error)) return false;
        right = reg_find(registry, ident);
        if (!lex_required(command, "method", &text, error)) return false;
        if (!lex_method(text, method, error)) return false;
        if (left == NULL || right == NULL) {
            err_set(error, "NOT_FOUND");
            return false;
        }
        if (strcmp(left->ident, right->ident) == 0) {
            err_set(error, "SELF");
            return false;
        }
        if (!met_correlate(left, right, method, &coeff, error)) return false;
        met_format_correlation(left, right, method, coeff, line, sizeof(line));
        printf("%s\n", line);
        return true;
    }
    if (strcmp(command->verb, "RANK") == 0) {
        static const char *const allowed[] = {"anchor", "method", "top", "group"};
        Series *anchor;
        char method[16];
        char group_text[2];
        const char *group = NULL;
        int64_t top;
        RankRow rows[DC_MAX_SERIES];
        int row_count = 0;
        int index;
        if (!lex_reject_unknown(command, allowed, 4, error)) return false;
        if (!lex_required(command, "anchor", &text, error)) return false;
        if (!lex_id(text, ident, error)) return false;
        anchor = reg_find(registry, ident);
        if (!lex_required(command, "method", &text, error)) return false;
        if (!lex_method(text, method, error)) return false;
        if (!lex_required(command, "top", &text, error)) return false;
        if (!lex_decode_int(text, 1, 10, &top, error)) return false;
        text = lex_get(command, "group");
        if (text != NULL) {
            if (!lex_group(text, &group_text[0], error)) return false;
            group = group_text;
        }
        if (anchor == NULL) {
            err_set(error, "NOT_FOUND");
            return false;
        }
        if (!srch_rank(registry, anchor, method, top, group,
                       rows, &row_count, error)) return false;
        met_format_rank_header(anchor->ident, method, row_count, line, sizeof(line));
        printf("%s\n", line);
        for (index = 0; index < row_count; index += 1) {
            met_format_rank_row(index + 1, rows[index].ident, rows[index].coeff,
                                line, sizeof(line));
            printf("%s\n", line);
        }
        return true;
    }
    if (strcmp(command->verb, "REPORT") == 0) {
        static const char *const allowed[] = {"id"};
        Series *series;
        if (!lex_reject_unknown(command, allowed, 1, error)) return false;
        if (!lex_required(command, "id", &text, error)) return false;
        if (!lex_id(text, ident, error)) return false;
        series = reg_find(registry, ident);
        if (series == NULL) {
            err_set(error, "NOT_FOUND");
            return false;
        }
        met_format_report(series, line, sizeof(line));
        printf("%s\n", line);
        return true;
    }
    err_set(error, "CMD");
    return false;
}

static bool blank_line(const char *line) {
    while (*line != '\0') {
        if (!isspace((unsigned char)*line)) {
            return false;
        }
        line += 1;
    }
    return true;
}

int main(void) {
    Registry registry;
    Journal *journal;
    char line[1024];
    reg_init(&registry);
    journal = jrn_create(DC_MAX_FRAMES);
    if (journal == NULL) {
        return 0;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LexCommand command;
        Error error;
        if (blank_line(line)) {
            continue;
        }
        if (!lex_parse(line, &command, &error)) {
            printf("ERR %s\n", error.code);
            continue;
        }
        if (strcmp(command.verb, "EXIT") == 0 || strcmp(command.verb, "QUIT") == 0) {
            break;
        }
        if (!dispatch(&command, &registry, journal, &error)) {
            printf("ERR %s\n", error.code);
        }
    }
    jrn_destroy(journal);
    return 0;
}
