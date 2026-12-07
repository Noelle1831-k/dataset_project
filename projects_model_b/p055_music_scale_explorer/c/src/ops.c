#include "common.h"

static Registry g_registry;
static Journal g_journal;
static bool g_ready = false;

static const char *const DEFINE_KEYS[] = {"id", "name", "root", "pattern",
                                          "rating"};
static const char *const UPDATE_KEYS[] = {"id", "name", "root", "pattern",
                                          "rating"};
static const char *const FILTER_KEYS[] = {
    "root", "min_deg", "max_deg", "min_rating", "max_rating",
    "sort", "desc", "limit"
};
static const char *const ID_KEYS[] = {"id"};
static const char *const STEP_KEYS[] = {"steps"};
static const char *const DEFINE_REQUIRED[] = {"id", "name", "root", "pattern"};

static StatusCode commit_state(void) {
    g_registry.revision += 1;
    return jrn_capture(&g_journal, &g_registry);
}

static StatusCode op_define(const TokenList *tokens, Output *out) {
    FieldSet fields;
    StatusCode status = lex_parse_fields(
        tokens, DEFINE_KEYS,
        (int)(sizeof(DEFINE_KEYS) / sizeof(DEFINE_KEYS[0])), &fields);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_fields(
        &fields, DEFINE_REQUIRED,
        (int)(sizeof(DEFINE_REQUIRED) / sizeof(DEFINE_REQUIRED[0])));
    if (status != ST_OK) {
        return status;
    }

    const char *raw_id = lex_get_field(&fields, "id");
    const char *raw_name = lex_get_field(&fields, "name");
    const char *raw_root = lex_get_field(&fields, "root");
    const char *raw_pattern = lex_get_field(&fields, "pattern");
    status = lex_parse_id(raw_id);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_name(raw_name);
    if (status != ST_OK) {
        return status;
    }
    int64_t root = 0;
    status = lex_parse_int(raw_root, 0, 11, &root);
    if (status != ST_OK) {
        return status;
    }
    int64_t rating = 500;
    if (lex_has_field(&fields, "rating")) {
        status = lex_parse_int(lex_get_field(&fields, "rating"), 0, 1000,
                               &rating);
        if (status != ST_OK) {
            return status;
        }
    }
    int steps[MAX_STEPS];
    int step_count = 0;
    status = lex_parse_pattern(raw_pattern, steps, &step_count);
    if (status != ST_OK) {
        return status;
    }

    Scale scale;
    status = dom_make_scale(raw_id, raw_name, (int)root, (int)rating, steps,
                            step_count, &scale);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(&g_registry, &scale);
    if (status != ST_OK) {
        return status;
    }
    status = commit_state();
    if (status != ST_OK) {
        return status;
    }
    met_out_addf(out, "OK DEFINE id=%s rev=%" PRId64 " count=%d",
                 scale.id, g_registry.revision, reg_count(&g_registry));
    return ST_OK;
}

static StatusCode op_update(const TokenList *tokens, Output *out) {
    FieldSet fields;
    StatusCode status = lex_parse_fields(
        tokens, UPDATE_KEYS,
        (int)(sizeof(UPDATE_KEYS) / sizeof(UPDATE_KEYS[0])), &fields);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_fields(&fields, ID_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *raw_id = lex_get_field(&fields, "id");
    status = lex_parse_id(raw_id);
    if (status != ST_OK) {
        return status;
    }
    const Scale *current = reg_get(&g_registry, raw_id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }

    Scale next;
    dom_copy_scale(&next, current);
    if (lex_has_field(&fields, "name")) {
        const char *raw_name = lex_get_field(&fields, "name");
        status = lex_parse_name(raw_name);
        if (status != ST_OK) {
            return status;
        }
        strcpy(next.name, raw_name);
    }
    if (lex_has_field(&fields, "root")) {
        int64_t root = 0;
        status = lex_parse_int(lex_get_field(&fields, "root"), 0, 11, &root);
        if (status != ST_OK) {
            return status;
        }
        next.root = (int)root;
    }
    if (lex_has_field(&fields, "pattern")) {
        int steps[MAX_STEPS];
        int step_count = 0;
        status = lex_parse_pattern(lex_get_field(&fields, "pattern"), steps,
                                   &step_count);
        if (status != ST_OK) {
            return status;
        }
        for (int index = 0; index < step_count; index++) {
            next.steps[index] = steps[index];
        }
        next.step_count = step_count;
    }
    if (lex_has_field(&fields, "rating")) {
        int64_t rating = 0;
        status = lex_parse_int(lex_get_field(&fields, "rating"), 0, 1000,
                               &rating);
        if (status != ST_OK) {
            return status;
        }
        next.rating = (int)rating;
    }
    if (!lex_has_field(&fields, "name") && !lex_has_field(&fields, "root") &&
        !lex_has_field(&fields, "pattern") &&
        !lex_has_field(&fields, "rating")) {
        return ST_BAD_ARG;
    }
    status = reg_replace(&g_registry, &next);
    if (status != ST_OK) {
        return status;
    }
    status = commit_state();
    if (status != ST_OK) {
        return status;
    }
    met_out_addf(out, "OK UPDATE id=%s rev=%" PRId64, raw_id,
                 g_registry.revision);
    return ST_OK;
}

static StatusCode op_remove(const TokenList *tokens, Output *out) {
    FieldSet fields;
    StatusCode status = lex_parse_fields(tokens, ID_KEYS, 1, &fields);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_fields(&fields, ID_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *raw_id = lex_get_field(&fields, "id");
    status = lex_parse_id(raw_id);
    if (status != ST_OK) {
        return status;
    }
    status = reg_remove(&g_registry, raw_id);
    if (status != ST_OK) {
        return status;
    }
    status = commit_state();
    if (status != ST_OK) {
        return status;
    }
    met_out_addf(out, "OK REMOVE id=%s rev=%" PRId64 " count=%d", raw_id,
                 g_registry.revision, reg_count(&g_registry));
    return ST_OK;
}

static StatusCode op_inspect(const TokenList *tokens, Output *out) {
    FieldSet fields;
    StatusCode status = lex_parse_fields(tokens, ID_KEYS, 1, &fields);
    if (status != ST_OK) {
        return status;
    }
    status = lex_require_fields(&fields, ID_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    const char *raw_id = lex_get_field(&fields, "id");
    status = lex_parse_id(raw_id);
    if (status != ST_OK) {
        return status;
    }
    const Scale *scale = reg_get(&g_registry, raw_id);
    if (scale == NULL) {
        return ST_NOT_FOUND;
    }
    char line[MAX_OUT_LEN];
    met_scale_line(scale, line, sizeof(line));
    met_out_add(out, line);
    return ST_OK;
}

static StatusCode op_filter(const TokenList *tokens, Output *out) {
    FieldSet fields;
    StatusCode status = lex_parse_fields(
        tokens, FILTER_KEYS,
        (int)(sizeof(FILTER_KEYS) / sizeof(FILTER_KEYS[0])), &fields);
    if (status != ST_OK) {
        return status;
    }

    SearchCriteria criteria;
    criteria.has_root = false;
    criteria.root = 0;
    criteria.min_deg = 0;
    criteria.max_deg = 12;
    criteria.min_rating = 0;
    criteria.max_rating = 1000;
    int64_t decoded = 0;
    if (lex_has_field(&fields, "root")) {
        status = lex_parse_int(lex_get_field(&fields, "root"), 0, 11,
                               &decoded);
        if (status != ST_OK) {
            return status;
        }
        criteria.has_root = true;
        criteria.root = (int)decoded;
    }
    if (lex_has_field(&fields, "min_deg")) {
        status = lex_parse_int(lex_get_field(&fields, "min_deg"), 0, 12,
                               &decoded);
        if (status != ST_OK) {
            return status;
        }
        criteria.min_deg = (int)decoded;
    }
    if (lex_has_field(&fields, "max_deg")) {
        status = lex_parse_int(lex_get_field(&fields, "max_deg"), 0, 12,
                               &decoded);
        if (status != ST_OK) {
            return status;
        }
        criteria.max_deg = (int)decoded;
    }
    if (lex_has_field(&fields, "min_rating")) {
        status = lex_parse_int(lex_get_field(&fields, "min_rating"), 0, 1000,
                               &decoded);
        if (status != ST_OK) {
            return status;
        }
        criteria.min_rating = (int)decoded;
    }
    if (lex_has_field(&fields, "max_rating")) {
        status = lex_parse_int(lex_get_field(&fields, "max_rating"), 0, 1000,
                               &decoded);
        if (status != ST_OK) {
            return status;
        }
        criteria.max_rating = (int)decoded;
    }
    if (criteria.min_deg > criteria.max_deg ||
        criteria.min_rating > criteria.max_rating) {
        return ST_BAD_RANGE;
    }

    const char *sort_field = "id";
    if (lex_has_field(&fields, "sort")) {
        int count = 0;
        const char *const *allowed = srch_sort_fields(&count);
        const char *raw_sort = lex_get_field(&fields, "sort");
        status = lex_parse_enum(raw_sort, allowed, count);
        if (status != ST_OK) {
            return status;
        }
        sort_field = raw_sort;
    }
    int flag = 0;
    if (lex_has_field(&fields, "desc")) {
        status = lex_parse_flag(lex_get_field(&fields, "desc"), &flag);
        if (status != ST_OK) {
            return status;
        }
    }
    int64_t limit = 0;
    if (lex_has_field(&fields, "limit")) {
        status = lex_parse_int(lex_get_field(&fields, "limit"), 0, 64, &limit);
        if (status != ST_OK) {
            return status;
        }
    }

    FilterResult result;
    status = srch_filter(&g_registry, &criteria, sort_field, flag == 1,
                         (int)limit, &result);
    if (status != ST_OK) {
        return status;
    }
    met_out_addf(out, "OK FILTER matched=%d returned=%d", result.matched,
                 result.row_count);
    for (int index = 0; index < result.row_count; index++) {
        char line[MAX_OUT_LEN];
        met_filter_row(&result.rows[index], line, sizeof(line));
        met_out_add(out, line);
    }
    return ST_OK;
}

static StatusCode op_report(const TokenList *tokens, Output *out) {
    if (tokens->count != 0) {
        return ST_BAD_ARG;
    }
    char line[MAX_OUT_LEN];
    met_report(&g_registry, line, sizeof(line));
    met_out_add(out, line);
    return ST_OK;
}

static StatusCode op_rollback(const TokenList *tokens, Output *out) {
    FieldSet fields;
    StatusCode status = lex_parse_fields(tokens, STEP_KEYS, 1, &fields);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 1;
    if (lex_has_field(&fields, "steps")) {
        status = lex_parse_int(lex_get_field(&fields, "steps"), 1, 128,
                               &steps);
        if (status != ST_OK) {
            return status;
        }
    }
    status = jrn_rollback(&g_journal, &g_registry, (int)steps);
    if (status != ST_OK) {
        return status;
    }
    met_out_addf(out, "OK ROLLBACK steps=%" PRId64 " rev=%" PRId64
                 " count=%d history=%d", steps, g_registry.revision,
                 reg_count(&g_registry), jrn_history(&g_journal));
    return ST_OK;
}

void ops_init(void) {
    reg_init(&g_registry);
    jrn_init(&g_journal, &g_registry);
    g_ready = true;
}

StatusCode ops_execute(const char *command, const TokenList *tokens,
                       Output *out) {
    met_out_reset(out);
    if (!g_ready) {
        ops_init();
    }
    TokenList args;
    args.count = tokens->count - 1;
    for (int index = 1; index < tokens->count; index++) {
        strcpy(args.tokens[index - 1], tokens->tokens[index]);
    }
    if (strcmp(command, "DEFINE") == 0) {
        return op_define(&args, out);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return op_update(&args, out);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return op_remove(&args, out);
    }
    if (strcmp(command, "INSPECT") == 0) {
        return op_inspect(&args, out);
    }
    if (strcmp(command, "FILTER") == 0) {
        return op_filter(&args, out);
    }
    if (strcmp(command, "REPORT") == 0) {
        return op_report(&args, out);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return op_rollback(&args, out);
    }
    return ST_BAD_COMMAND;
}
