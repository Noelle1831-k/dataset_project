#include "common.h"

static bool blank_line(const char *line) {
    size_t index;
    for (index = 0; line[index] != '\0'; ++index) {
        if (!isspace((unsigned char)line[index])) {
            return false;
        }
    }
    return true;
}

static int emit_status(StatusCode status, char *out, size_t cap) {
    snprintf(out, cap, "ERR %s", status_code(status));
    return 0;
}

static int handle_filter(const Fields *fields, Registry *registry, char *out, size_t cap) {
    FilterPlan plan;
    ElementList all;
    ElementList selected;
    StatusCode status;
    if (srch_decode(fields, &plan) != ST_OK) {
        return emit_status(ST_BAD_ARG, out, cap);
    }
    if (reg_all(registry, &all) != ST_OK) {
        return emit_status(ST_BAD_ARG, out, cap);
    }
    status = srch_apply(&all, &plan, &selected);
    list_free(&all);
    if (status != ST_OK) {
        return emit_status(ST_BAD_ARG, out, cap);
    }
    met_emit_filter(&selected, stdout);
    list_free(&selected);
    out[0] = '\0';
    return 0;
}

static int handle_report(const Fields *fields, Registry *registry, char *out, size_t cap) {
    if (fld_has(fields, "id")) {
        static const char *const required[] = {"id"};
        char eid[ID_MAX + 1];
        Element *item;
        if (lex_check_keys(fields, required, 1, NULL, 0) != ST_OK) {
            return emit_status(ST_BAD_ARG, out, cap);
        }
        if (lex_parse_id(fld_get(fields, "id"), eid) != ST_OK) {
            return emit_status(ST_BAD_ARG, out, cap);
        }
        item = reg_get(registry, eid);
        if (item == NULL) {
            return emit_status(ST_NOT_FOUND, out, cap);
        }
        met_item_report(item, out, cap);
        return 0;
    }
    {
        static const char *const required[] = {"scope"};
        if (lex_check_keys(fields, required, 1, NULL, 0) != ST_OK) {
            return emit_status(ST_BAD_ARG, out, cap);
        }
        if (strcmp(fld_get(fields, "scope"), "all") != 0) {
            return emit_status(ST_BAD_ARG, out, cap);
        }
        if (met_summary_report(registry, out, cap) != ST_OK) {
            return emit_status(ST_BAD_ARG, out, cap);
        }
        return 0;
    }
}

static int dispatch(const Lexed *lexed, Ops *ops, Registry *registry, char *out, size_t cap) {
    const Fields *fields = &lexed->fields;
    StatusCode status;
    if (strcmp(lexed->command, "REGISTER") == 0) {
        status = ops_register(ops, fields, out, cap);
    } else if (strcmp(lexed->command, "UPDATE") == 0) {
        status = ops_update(ops, fields, out, cap);
    } else if (strcmp(lexed->command, "REMOVE") == 0) {
        status = ops_remove(ops, fields, out, cap);
    } else if (strcmp(lexed->command, "ALIGN") == 0) {
        status = ops_align(ops, fields, out, cap);
    } else if (strcmp(lexed->command, "ROLLBACK") == 0) {
        status = ops_rollback(ops, fields, out, cap);
    } else if (strcmp(lexed->command, "FILTER") == 0) {
        return handle_filter(fields, registry, out, cap);
    } else if (strcmp(lexed->command, "REPORT") == 0) {
        return handle_report(fields, registry, out, cap);
    } else {
        status = ST_BAD_SYNTAX;
    }
    if (status != ST_OK) {
        return emit_status(status, out, cap);
    }
    return 0;
}

int main(void) {
    Registry registry;
    Journal journal;
    Ops ops;
    Lexed lexed;
    char line[LINE_MAX_BYTES];
    char output[512];
    reg_init(&registry);
    jrn_init(&journal);
    ops.registry = &registry;
    ops.journal = &journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        StatusCode status;
        if (blank_line(line)) {
            continue;
        }
        status = lex_decode(line, &lexed);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
            continue;
        }
        if (strcmp(lexed.command, "EXIT") == 0 || strcmp(lexed.command, "QUIT") == 0) {
            break;
        }
        output[0] = '\0';
        dispatch(&lexed, &ops, &registry, output, sizeof(output));
        if (output[0] != '\0') {
            printf("%s\n", output);
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
