#include "common.h"

static void print_status(StatusCode status, const char *out) {
    if (status == ST_OK) {
        fputs(out, stdout);
    } else {
        printf("%s\n", lex_error_text(status));
    }
}

static StatusCode handle_filter(const Registry *reg, int argc, char **argv,
                                char *out, size_t cap) {
    if (argc != 4) {
        return ST_BAD_ARG;
    }
    FieldId field;
    CompareOp op;
    if (!lex_parse_field(argv[1], &field) || !lex_parse_op(argv[2], &op)) {
        return ST_SYNTAX;
    }
    ParsedInt value = lex_parse_int(argv[3], 0, 2000);
    if (!value.ok) {
        return value.error;
    }
    const Planet *rows[MAX_PLANETS];
    int found = srch_filter(reg, field, op, value.value, rows, MAX_PLANETS);
    size_t used = 0;
    int written = snprintf(out, cap, "OK FILTER %d", found);
    if (written < 0) {
        return ST_SYNTAX;
    }
    used = (size_t)written;
    for (int index = 0; index < found && used < cap; index++) {
        written = snprintf(out + used, cap - used, " %s", rows[index]->id);
        if (written < 0) {
            break;
        }
        used += (size_t)written;
    }
    return ST_OK;
}

static StatusCode handle_leaderboard(const Registry *reg, int argc, char **argv,
                                     char *out, size_t cap) {
    if (argc != 3) {
        return ST_BAD_ARG;
    }
    FieldId field;
    if (!lex_parse_field(argv[1], &field)) {
        return ST_SYNTAX;
    }
    ParsedInt limit = lex_parse_int(argv[2], 1, 20);
    if (!limit.ok) {
        return limit.error;
    }
    const Planet *rows[MAX_PLANETS];
    int found = srch_leaderboard(reg, field, limit.value, rows, MAX_PLANETS);
    size_t used = 0;
    int written = snprintf(out, cap, "OK LEADERBOARD %d", found);
    if (written < 0) {
        return ST_SYNTAX;
    }
    used = (size_t)written;
    for (int index = 0; index < found && used < cap; index++) {
        written = snprintf(out + used, cap - used, " %s=%d", rows[index]->id,
                           dom_field_value(rows[index], field));
        if (written < 0) {
            break;
        }
        used += (size_t)written;
    }
    return ST_OK;
}

static bool dispatch(int argc, char **argv, Registry *reg, Journal *journal,
                     char *out, size_t cap) {
    const char *command = argv[0];
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return true;
    }
    StatusCode status = ST_OK;
    if (strcmp(command, "REGISTER") == 0) {
        status = ops_register(reg, journal, argc, argv, out, cap);
    } else if (strcmp(command, "UPGRADE") == 0) {
        status = ops_upgrade(reg, journal, argc, argv, out, cap);
    } else if (strcmp(command, "REMOVE") == 0) {
        status = ops_remove(reg, journal, argc, argv, out, cap);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        status = ops_rollback(reg, journal, argc, argv, out, cap);
    } else if (strcmp(command, "FILTER") == 0) {
        status = handle_filter(reg, argc, argv, out, cap);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        status = handle_leaderboard(reg, argc, argv, out, cap);
    } else if (strcmp(command, "REPORT") == 0) {
        if (argc != 1) {
            status = ST_BAD_ARG;
        } else {
            met_report(reg, out, cap);
        }
    } else {
        printf("ERR COMMAND\n");
        return false;
    }
    if (status == ST_OK) {
        if (strcmp(command, "REPORT") == 0) {
            fputs(out, stdout);
        } else {
            print_status(status, out);
            putchar('\n');
        }
    } else {
        print_status(status, out);
    }
    return false;
}

int main(void) {
    Registry *reg = (Registry *)calloc(1, sizeof(Registry));
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    if (reg == NULL || journal == NULL) {
        printf("ERR CAPACITY\n");
        free(reg);
        free(journal);
        return 0;
    }
    reg_init(reg);
    jrn_init(journal, reg);
    char line[LINE_SIZE];
    char out[8192];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int argc = lex_tokenize(line, tokens, MAX_TOKENS);
        if (argc == 0) {
            continue;
        }
        if (dispatch(argc, tokens, reg, journal, out, sizeof(out))) {
            break;
        }
    }
    free(journal);
    free(reg);
    return 0;
}
