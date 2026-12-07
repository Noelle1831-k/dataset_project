#include "common.h"

static char sort_field[8];
static bool sort_descending;

static StatusCode parse_query(char tokens[][TOKEN_LEN], int count, QuerySpec *spec) {
    spec->term_count = 0;
    spec->descending = false;
    spec->limit = 100;
    snprintf(spec->sort_field, sizeof(spec->sort_field), "id");
    for (int index = 0; index < count; index++) {
        char field[16];
        char op[3];
        char value[24];
        if (!lex_split_filter(tokens[index], field, sizeof(field), op, sizeof(op),
                              value, sizeof(value))) return ST_SYNTAX;
        if (strcmp(field, "sort") == 0) {
            char *colon = strchr(value, ':');
            if (colon == value || (colon != NULL && strchr(colon + 1, ':') != NULL) ||
                (colon != NULL && colon[1] == '\0')) return ST_SYNTAX;
            size_t field_len = colon == NULL ? strlen(value) : (size_t)(colon - value);
            if (field_len >= sizeof(spec->sort_field)) return ST_BAD_ARG;
            memcpy(spec->sort_field, value, field_len);
            spec->sort_field[field_len] = '\0';
            if (strcmp(spec->sort_field, "id") != 0 &&
                strcmp(spec->sort_field, "w") != 0 &&
                strcmp(spec->sort_field, "h") != 0 &&
                strcmp(spec->sort_field, "bg") != 0 &&
                strcmp(spec->sort_field, "rev") != 0 &&
                strcmp(spec->sort_field, "ink") != 0) return ST_BAD_ARG;
            if (colon != NULL) {
                if (strcmp(colon + 1, "asc") == 0) spec->descending = false;
                else if (strcmp(colon + 1, "desc") == 0) spec->descending = true;
                else return ST_BAD_ARG;
            }
            continue;
        }
        if (strcmp(field, "limit") == 0) {
            if (!lex_int(value, &spec->limit)) return ST_TYPE;
            if (!dom_in_range(spec->limit, 1, 100)) return ST_RANGE;
            continue;
        }
        if (spec->term_count >= MAX_TERMS) return ST_BAD_ARG;
        FilterTerm *term = &spec->terms[spec->term_count];
        snprintf(term->field, sizeof(term->field), "%s", field);
        snprintf(term->op, sizeof(term->op), "%s", op);
        if (strcmp(field, "id") == 0) {
            if (strcmp(op, "=") != 0) return ST_BAD_ARG;
            snprintf(term->text, sizeof(term->text), "%s", value);
        } else if (strcmp(field, "filter") == 0) {
            char name[10];
            lex_upper(value, name, sizeof(name));
            if (strcmp(op, "=") != 0 || !dom_valid_filter(name)) return ST_BAD_ARG;
            snprintf(term->text, sizeof(term->text), "%s", name);
        } else if (strcmp(field, "state") == 0) {
            char state[10];
            for (size_t position = 0; position < strlen(value) && position < 9; position++) {
                state[position] = (char)tolower((unsigned char)value[position]);
            }
            state[strlen(value) < 9 ? strlen(value) : 9] = '\0';
            if (strcmp(op, "=") != 0 ||
                (strcmp(state, "active") != 0 && strcmp(state, "removed") != 0)) {
                return ST_BAD_ARG;
            }
            snprintf(term->text, sizeof(term->text), "%s", state);
        } else {
            Image dummy;
            memset(&dummy, 0, sizeof(dummy));
            int64_t ignored = 0;
            if (!met_int_field(&dummy, field, &ignored)) return ST_BAD_ARG;
            if (!lex_int(value, &term->number)) return ST_TYPE;
            term->numeric = true;
        }
        spec->term_count++;
    }
    bool has_state = false;
    for (int index = 0; index < spec->term_count; index++) {
        if (strcmp(spec->terms[index].field, "state") == 0) has_state = true;
    }
    if (!has_state) {
        FilterTerm *term = &spec->terms[spec->term_count++];
        snprintf(term->field, sizeof(term->field), "state");
        snprintf(term->op, sizeof(term->op), "=");
        snprintf(term->text, sizeof(term->text), "active");
    }
    return ST_OK;
}

static bool matches(const Image *image, const QuerySpec *spec) {
    for (int index = 0; index < spec->term_count; index++) {
        const FilterTerm *term = &spec->terms[index];
        bool result;
        if (strcmp(term->field, "id") == 0) {
            result = strcmp(image->id, term->text) == 0;
        } else if (strcmp(term->field, "filter") == 0) {
            result = strcmp(image->filter_name, term->text) == 0;
        } else if (strcmp(term->field, "state") == 0) {
            result = strcmp(dom_state_name(image), term->text) == 0;
        } else {
            int64_t current = 0;
            met_int_field(image, term->field, &current);
            if (strcmp(term->op, "=") == 0) result = current == term->number;
            else if (strcmp(term->op, "<") == 0) result = current < term->number;
            else if (strcmp(term->op, "<=") == 0) result = current <= term->number;
            else if (strcmp(term->op, ">") == 0) result = current > term->number;
            else result = current >= term->number;
        }
        if (!result) return false;
    }
    return true;
}

static int compare_query(const void *left, const void *right) {
    const Image *a = (const Image *)left;
    const Image *b = (const Image *)right;
    if (strcmp(sort_field, "id") == 0) {
        int result = strcmp(a->id, b->id);
        return sort_descending ? -result : result;
    }
    int64_t left_value = 0;
    int64_t right_value = 0;
    met_int_field(a, sort_field, &left_value);
    met_int_field(b, sort_field, &right_value);
    if (left_value != right_value) {
        int result = left_value > right_value ? 1 : -1;
        return sort_descending ? -result : result;
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_find(const Registry *registry, char tokens[][TOKEN_LEN], int count,
                     char *output, size_t cap) {
    QuerySpec spec;
    StatusCode status = parse_query(tokens, count, &spec);
    if (status != ST_OK) return status;
    Image matched[REG_MAX];
    int amount = reg_collect_all(registry, matched, REG_MAX);
    int matched_count = 0;
    for (int index = 0; index < amount; index++) {
        if (matches(&matched[index], &spec)) matched[matched_count++] = matched[index];
    }
    snprintf(sort_field, sizeof(sort_field), "%s", spec.sort_field);
    sort_descending = spec.descending;
    qsort(matched, (size_t)matched_count, sizeof(Image), compare_query);
    int shown = matched_count;
    if (shown > spec.limit) shown = (int)spec.limit;
    size_t used = 0;
    output[0] = '\0';
    str_append(output, cap, &used, "FOUND n=%d", shown);
    for (int index = 0; index < shown; index++) {
        char row[256];
        met_render_row(&matched[index], row, sizeof(row));
        str_append(output, cap, &used, "\n%s", row);
    }
    return ST_OK;
}

StatusCode srch_rank(const Registry *registry, char tokens[][TOKEN_LEN], int count,
                     char *output, size_t cap) {
    if (count != 2) return ST_SYNTAX;
    char field[8];
    for (size_t index = 0; index < strlen(tokens[0]) && index < 7; index++) {
        field[index] = (char)tolower((unsigned char)tokens[0][index]);
    }
    field[strlen(tokens[0]) < 7 ? strlen(tokens[0]) : 7] = '\0';
    if (strcmp(field, "w") != 0 && strcmp(field, "h") != 0 &&
        strcmp(field, "rev") != 0 && strcmp(field, "ink") != 0) return ST_BAD_ARG;
    int64_t requested = 0;
    if (!lex_int(tokens[1], &requested)) return ST_TYPE;
    if (!dom_in_range(requested, 1, 50)) return ST_RANGE;
    Image active[REG_MAX];
    int amount = reg_collect_active(registry, active, REG_MAX);
    snprintf(sort_field, sizeof(sort_field), "%s", field);
    sort_descending = true;
    qsort(active, (size_t)amount, sizeof(Image), compare_query);
    int shown = amount;
    if (shown > requested) shown = (int)requested;
    size_t used = 0;
    output[0] = '\0';
    str_append(output, cap, &used, "RANK metric=%s k=%" PRId64, field, requested);
    for (int index = 0; index < shown; index++) {
        str_append(output, cap, &used, "\nROW rank=%d id=%s value=%" PRId64,
                   index + 1, active[index].id, met_metric_value(&active[index], field));
    }
    return ST_OK;
}
