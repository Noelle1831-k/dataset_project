#include "common.h"

static const char *status_name(StatusCode status) {
    if (status == ST_BAD_ARG) return "ARG";
    if (status == ST_NOT_FOUND) return "NOT_FOUND";
    if (status == ST_DUPLICATE) return "DUPLICATE";
    if (status == ST_EMPTY) return "EMPTY";
    return "SYNTAX";
}

static int read_id(const ParsedLine *parsed, char out[13]) {
    const char *value = lex_text_field(parsed, "id");
    if (value == NULL || !dom_valid_id(value)) return ST_BAD_ARG;
    snprintf(out, 13, "%s", value);
    return ST_OK;
}

static StatusCode dispatch(Registry *registry, Journal *journal, const ParsedLine *parsed,
                           int *stop) {
    const char *command = parsed->command;
    char id[13];
    char out[160];
    int status = ST_OK;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (parsed->field_count != 0) return ST_SYNTAX;
        *stop = 1;
        return ST_OK;
    }
    if (strcmp(command, "CREATE") == 0) {
        static const char *const req[] = {"id", "w", "h"};
        static const char *const allowed[] = {"id", "w", "h"};
        int64_t width = 0;
        int64_t height = 0;
        if ((status = lex_require_fields(parsed, req, 3)) != ST_OK) return status;
        if ((status = lex_reject_extra(parsed, allowed, 3)) != ST_OK) return status;
        if ((status = read_id(parsed, id)) != ST_OK) return status;
        if ((status = lex_int_field(parsed, "w", 1, DOM_MAX_DIM, &width)) != ST_OK) return status;
        if ((status = lex_int_field(parsed, "h", 1, DOM_MAX_DIM, &height)) != ST_OK) return status;
        status = ops_create(registry, journal, id, width, height, out, sizeof(out));
        if (status == ST_OK) printf("%s\n", out);
        return status;
    }
    if (strcmp(command, "STROKE") == 0) {
        static const char *const req[] = {"id", "x", "y", "size", "opacity"};
        static const char *const allowed[] = {"id", "x", "y", "size", "opacity"};
        int64_t x = 0, y = 0, size = 0, opacity = 0;
        if ((status = lex_require_fields(parsed, req, 5)) != ST_OK) return status;
        if ((status = lex_reject_extra(parsed, allowed, 5)) != ST_OK) return status;
        if ((status = read_id(parsed, id)) != ST_OK) return status;
        if ((status = lex_int_field(parsed, "x", 0, 255, &x)) != ST_OK) return status;
        if ((status = lex_int_field(parsed, "y", 0, 255, &y)) != ST_OK) return status;
        if ((status = lex_int_field(parsed, "size", 1, DOM_MAX_BRUSH, &size)) != ST_OK) return status;
        if ((status = lex_int_field(parsed, "opacity", 0, 100, &opacity)) != ST_OK) return status;
        status = ops_stroke(registry, journal, id, x, y, size, opacity, out, sizeof(out));
        if (status == ST_OK) printf("%s\n", out);
        return status;
    }
    if (strcmp(command, "ERASE") == 0) {
        static const char *const req[] = {"id", "x", "y", "size"};
        static const char *const allowed[] = {"id", "x", "y", "size"};
        int64_t x = 0, y = 0, size = 0;
        if ((status = lex_require_fields(parsed, req, 4)) != ST_OK) return status;
        if ((status = lex_reject_extra(parsed, allowed, 4)) != ST_OK) return status;
        if ((status = read_id(parsed, id)) != ST_OK) return status;
        if ((status = lex_int_field(parsed, "x", 0, 255, &x)) != ST_OK) return status;
        if ((status = lex_int_field(parsed, "y", 0, 255, &y)) != ST_OK) return status;
        if ((status = lex_int_field(parsed, "size", 1, DOM_MAX_BRUSH, &size)) != ST_OK) return status;
        status = ops_erase(registry, journal, id, x, y, size, out, sizeof(out));
        if (status == ST_OK) printf("%s\n", out);
        return status;
    }
    if (strcmp(command, "REORDER") == 0) {
        static const char *const req[] = {"id", "z"};
        static const char *const allowed[] = {"id", "z"};
        int64_t z = 0;
        if ((status = lex_require_fields(parsed, req, 2)) != ST_OK) return status;
        if ((status = lex_reject_extra(parsed, allowed, 2)) != ST_OK) return status;
        if ((status = read_id(parsed, id)) != ST_OK) return status;
        if ((status = lex_int_field(parsed, "z", 0, DOM_MAX_Z, &z)) != ST_OK) return status;
        status = ops_reorder(registry, journal, id, z, out, sizeof(out));
        if (status == ST_OK) printf("%s\n", out);
        return status;
    }
    if (strcmp(command, "FILTER") == 0) {
        static const char *const allowed[] = {"id", "min", "max", "z", "sort", "order", "limit"};
        FilterOptions options;
        Layer rows[DOM_MAX_LAYERS];
        int count = 0;
        int index = 0;
        const char *text = NULL;
        memset(&options, 0, sizeof(options));
        options.maximum = 1000000000;
        options.limit = 50;
        if ((status = lex_reject_extra(parsed, allowed, 7)) != ST_OK) return status;
        if (lex_field_index(parsed, "min") >= 0 &&
            (status = lex_int_field(parsed, "min", 0, 1000000000, &options.minimum)) != ST_OK) return status;
        if (lex_field_index(parsed, "max") >= 0 &&
            (status = lex_int_field(parsed, "max", 0, 1000000000, &options.maximum)) != ST_OK) return status;
        if (lex_field_index(parsed, "z") >= 0) {
            options.has_z = 1;
            if ((status = lex_int_field(parsed, "z", 0, DOM_MAX_Z, &options.z)) != ST_OK) return status;
        }
        if (lex_field_index(parsed, "id") >= 0) {
            options.has_id = 1;
            if ((status = read_id(parsed, options.id)) != ST_OK) return status;
        }
        text = lex_text_field(parsed, "sort");
        if (text != NULL) {
            if (strcmp(text, "id") == 0) options.sort_mode = 0;
            else if (strcmp(text, "z") == 0) options.sort_mode = 1;
            else if (strcmp(text, "coverage") == 0) options.sort_mode = 2;
            else return ST_BAD_ARG;
        }
        text = lex_text_field(parsed, "order");
        if (text != NULL) {
            if (strcmp(text, "asc") == 0) options.descending = 0;
            else if (strcmp(text, "desc") == 0) options.descending = 1;
            else return ST_BAD_ARG;
        }
        if (lex_field_index(parsed, "limit") >= 0 &&
            (status = lex_int_field(parsed, "limit", 1, 50, &options.limit)) != ST_OK) return status;
        srch_filter(registry, &options, rows, DOM_MAX_LAYERS, &count);
        if (count == 0) printf("EMPTY\n");
        for (index = 0; index < count; index += 1) {
            printf("MATCH id=%s coverage=%" PRId64 " z=%" PRId64 "\n",
                   rows[index].id, rows[index].coverage, rows[index].z);
        }
        return ST_OK;
    }
    if (strcmp(command, "REPORT") == 0) {
        static const char *const allowed[] = {"top"};
        int64_t top_count = 3;
        if ((status = lex_reject_extra(parsed, allowed, 1)) != ST_OK) return status;
        if (lex_field_index(parsed, "top") >= 0 &&
            (status = lex_int_field(parsed, "top", 1, 10, &top_count)) != ST_OK) return status;
        met_render(registry, top_count, stdout);
        return ST_OK;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        static const char *const req[] = {"steps"};
        static const char *const allowed[] = {"steps"};
        int64_t steps = 0;
        int64_t replayed = 0;
        if ((status = lex_require_fields(parsed, req, 1)) != ST_OK) return status;
        if ((status = lex_reject_extra(parsed, allowed, 1)) != ST_OK) return status;
        if ((status = lex_int_field(parsed, "steps", 1, 64, &steps)) != ST_OK) return status;
        replayed = jrn_rollback(journal, registry, steps);
        if (replayed < 0) return ST_EMPTY;
        printf("OK ROLLBACK steps=%" PRId64 " layers=%" PRId64 "\n", replayed, reg_count(registry));
        return ST_OK;
    }
    return ST_SYNTAX;
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[4096];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        int stop = 0;
        int status = lex_parse_line(line, &parsed);
        if (status == ST_OK && parsed.blank) continue;
        if (status == ST_OK) status = dispatch(&registry, &journal, &parsed, &stop);
        if (status != ST_OK) printf("ERR %s\n", status_name((StatusCode)status));
        if (stop) break;
    }
    return 0;
}
