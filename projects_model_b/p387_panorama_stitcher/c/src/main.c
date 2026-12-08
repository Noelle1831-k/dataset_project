#include "common.h"

static char *trim_line(char *line) {
    while (*line != '\0' && isspace((unsigned char)*line)) {
        ++line;
    }
    char *end = line + strlen(line);
    while (end > line && isspace((unsigned char)end[-1])) {
        --end;
    }
    *end = '\0';
    return line;
}

static bool lower_copy(const char *source, char *target, size_t capacity) {
    if (strlen(source) >= capacity) {
        return false;
    }
    memcpy(target, source, strlen(source) + 1);
    lex_lower(target);
    return true;
}

static StatusCode handle_filter(const Args *args, const Registry *registry, char *out,
                                size_t capacity) {
    static const char *const allowed[] = {"field", "min", "max", "sort", "order", "limit"};
    for (int i = 0; i < args->count; ++i) {
        bool known = false;
        for (int j = 0; j < 6; ++j) {
            if (strcmp(args->items[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    char field[17] = "exposure";
    const Arg *field_arg = lex_find_arg(args, "field");
    if (field_arg != NULL && !lower_copy(field_arg->value, field, sizeof(field))) {
        return ST_BAD_ARG;
    }
    char sort_field[17];
    memcpy(sort_field, field, strlen(field) + 1);
    const Arg *sort_arg = lex_find_arg(args, "sort");
    if (sort_arg != NULL && !lower_copy(sort_arg->value, sort_field, sizeof(sort_field))) {
        return ST_BAD_ARG;
    }
    if (!srch_is_field(field) || !srch_is_field(sort_field)) {
        return ST_BAD_ARG;
    }
    int64_t low = INT64_C(-4611686018427387904);
    int64_t high = INT64_C(4611686018427387904);
    StatusCode status = ST_OK;
    if (lex_find_arg(args, "min") != NULL) {
        status = lex_read_int(args, "min", false, 0, &low);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_find_arg(args, "max") != NULL) {
        status = lex_read_int(args, "max", false, 0, &high);
        if (status != ST_OK) {
            return status;
        }
    }
    if (low > high) {
        return ST_RANGE;
    }
    char order[5] = "asc";
    const Arg *order_arg = lex_find_arg(args, "order");
    if (order_arg != NULL && !lower_copy(order_arg->value, order, sizeof(order))) {
        return ST_BAD_ARG;
    }
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        return ST_BAD_ARG;
    }
    int64_t limit = 0;
    if (lex_find_arg(args, "limit") != NULL) {
        status = lex_read_int(args, "limit", false, 0, &limit);
        if (status != ST_OK) {
            return status;
        }
        if (!dom_in_range(limit, 0, 64)) {
            return ST_RANGE;
        }
    }
    Frame picked[P387_MAX_FRAMES];
    int picked_count = srch_filter(registry->frames, registry->frame_count, field, low, high,
                                   sort_field, strcmp(order, "desc") == 0, limit, picked);
    char ids[P387_MAX_LINE] = "-";
    if (picked_count > 0) {
        size_t position = 0;
        for (int i = 0; i < picked_count; ++i) {
            if (i > 0) {
                ids[position++] = ',';
            }
            size_t length = strlen(picked[i].id);
            memcpy(ids + position, picked[i].id, length);
            position += length;
        }
        ids[position] = '\0';
    }
    snprintf(out, capacity, "OK FILTER field=%s count=%d ids=%s", field, picked_count, ids);
    return ST_OK;
}

static StatusCode handle_rollback(const Args *args, Journal *journal, char *out, size_t capacity) {
    if (args->count != 1 || strcmp(args->items[0].key, "steps") != 0) {
        return ST_BAD_ARG;
    }
    int64_t steps = 0;
    StatusCode status = lex_read_int(args, "steps", true, 0, &steps);
    if (status != ST_OK) {
        return status;
    }
    if (steps < 1) {
        return ST_BAD_ARG;
    }
    status = jrn_rollback(journal, steps);
    if (status != ST_OK) {
        return status;
    }
    jrn_describe(journal, steps, out, capacity);
    return ST_OK;
}

static bool execute(const Parsed *parsed, Registry *registry, Journal *journal) {
    if (strcmp(parsed->command, "EXIT") == 0 || strcmp(parsed->command, "QUIT") == 0) {
        return true;
    }
    char out[P387_MAX_LINE];
    StatusCode status;
    bool mutation = false;
    if (strcmp(parsed->command, "ROLLBACK") == 0) {
        status = handle_rollback(&parsed->args, journal, out, sizeof(out));
    } else if (strcmp(parsed->command, "FILTER") == 0) {
        status = handle_filter(&parsed->args, registry, out, sizeof(out));
    } else if (strcmp(parsed->command, "REPORT") == 0) {
        status = met_report(&parsed->args, registry, out, sizeof(out));
    } else {
        status = ops_dispatch(parsed->command, &parsed->args, registry, out, sizeof(out));
        mutation = status == ST_OK;
    }
    if (status != ST_OK) {
        printf("ERR %s\n", lex_status(status));
        return false;
    }
    printf("%s\n", out);
    if (mutation) {
        jrn_record(journal);
    }
    return false;
}

int main(void) {
    Registry registry;
    reg_init(&registry);
    Journal journal;
    if (jrn_init(&journal, &registry) != ST_OK) {
        printf("ERR LIMIT\n");
        return 0;
    }
    char line[P387_MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *text = trim_line(line);
        if (*text == '\0') {
            continue;
        }
        Parsed parsed;
        if (lex_parse_line(text, &parsed) != ST_OK) {
            printf("ERR %s\n", lex_status(parsed.error));
            continue;
        }
        if (execute(&parsed, &registry, &journal)) {
            break;
        }
    }
    jrn_free(&journal);
    return 0;
}
