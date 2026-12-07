#include "common.h"

typedef struct {
    char key[LEX_MAX_TOKENS][32];
    char value[LEX_MAX_TOKENS][LEX_MAX_TOKEN];
    int count;
} Fields;

typedef struct {
    const char **required;
    int required_count;
    const char **optional;
    int optional_count;
} KeySpec;

static bool parse_i64(const char *text, int64_t low, int64_t high,
                      int64_t *out, const char **error) {
    bool negative = text[0] == '-';
    const char *digits = negative ? text + 1 : text;
    size_t length = strlen(digits);
    if (length == 0) {
        *error = "ARG";
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        if (!isdigit((unsigned char)digits[index])) {
            *error = "ARG";
            return false;
        }
    }
    if (length > 9) {
        *error = "RANGE";
        return false;
    }
    int64_t value = 0;
    for (size_t index = 0; index < length; ++index) {
        value = value * 10 + (digits[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        *error = "RANGE";
        return false;
    }
    *out = value;
    return true;
}

static bool parse_id(const char *text, char output[17], const char **error) {
    size_t length = strlen(text);
    if (length == 0 || length > 16) {
        *error = "ARG";
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            *error = "ARG";
            return false;
        }
    }
    memcpy(output, text, length + 1);
    return true;
}

static bool field_high(const char *field, int64_t *high) {
    if (strcmp(field, "cpu") == 0 || strcmp(field, "mem") == 0 ||
        strcmp(field, "io") == 0) {
        *high = 1000000;
        return true;
    }
    if (strcmp(field, "calls") == 0) {
        *high = 100000;
        return true;
    }
    return false;
}

static bool decode_fields(char tokens[LEX_MAX_TOKENS][LEX_MAX_TOKEN],
                          int count, int start, Fields *fields, const char **error) {
    memset(fields, 0, sizeof(*fields));
    for (int index = start; index < count; ++index) {
        char *token = tokens[index];
        char *split = strchr(token, '=');
        if (split == NULL || strchr(split + 1, '=') != NULL) {
            *error = "SYNTAX";
            return false;
        }
        *split = '\0';
        if (token[0] == '\0' || fields->count >= LEX_MAX_TOKENS) {
            *error = "SYNTAX";
            return false;
        }
        for (int prior = 0; prior < fields->count; ++prior) {
            if (strcmp(fields->key[prior], token) == 0) {
                *error = "SYNTAX";
                return false;
            }
        }
        strncpy(fields->key[fields->count], token, 31);
        strncpy(fields->value[fields->count], split + 1, LEX_MAX_TOKEN - 1);
        fields->count += 1;
    }
    return true;
}

static const char *field_get(const Fields *fields, const char *key) {
    for (int index = 0; index < fields->count; ++index) {
        if (strcmp(fields->key[index], key) == 0) {
            return fields->value[index];
        }
    }
    return NULL;
}

static bool check_keys(const Fields *fields, const KeySpec *spec, const char **error) {
    for (int index = 0; index < spec->required_count; ++index) {
        if (field_get(fields, spec->required[index]) == NULL) {
            *error = "SYNTAX";
            return false;
        }
    }
    for (int index = 0; index < fields->count; ++index) {
        bool allowed = false;
        for (int key = 0; key < spec->required_count; ++key) {
            if (strcmp(fields->key[index], spec->required[key]) == 0) allowed = true;
        }
        for (int key = 0; key < spec->optional_count; ++key) {
            if (strcmp(fields->key[index], spec->optional[key]) == 0) allowed = true;
        }
        if (!allowed) {
            *error = "ARG";
            return false;
        }
    }
    return true;
}

ParseKind lex_parse(const char *raw, Request *request, const char **error) {
    static const char *register_keys[] = {"id", "cpu", "mem", "io", "calls"};
    static const char *update_keys[] = {"id", "field", "value"};
    static const char *remove_keys[] = {"id"};
    static const char *rollback_optional[] = {"steps"};
    static const char *filter_keys[] = {"field", "min", "max"};
    static const char *filter_optional[] = {"sort", "top"};
    static const char *board_keys[] = {"metric", "top"};
    static const char *report_optional[] = {"id"};
    char text[LEX_MAX_LINE + 1];
    size_t length = strlen(raw);
    while (length > 0 && (raw[length - 1] == '\n' || raw[length - 1] == '\r')) {
        length -= 1;
    }
    if (length > LEX_MAX_LINE) {
        *error = "SYNTAX";
        return PARSE_INVALID;
    }
    memcpy(text, raw, length);
    text[length] = '\0';
    char tokens[LEX_MAX_TOKENS][LEX_MAX_TOKEN];
    int count = 0;
    char *cursor = text;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor += 1;
        if (*cursor == '\0') break;
        char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor += 1;
        size_t token_length = (size_t)(cursor - start);
        if (count >= LEX_MAX_TOKENS || token_length >= LEX_MAX_TOKEN) {
            *error = "SYNTAX";
            return PARSE_INVALID;
        }
        memcpy(tokens[count], start, token_length);
        tokens[count][token_length] = '\0';
        count += 1;
    }
    if (count == 0) return PARSE_BLANK;
    memset(request, 0, sizeof(*request));
    request->steps = 1;
    strcpy(request->sort, "id");
    char *verb = tokens[0];
    if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
        if (count != 1) {
            *error = "SYNTAX";
            return PARSE_INVALID;
        }
        request->verb = strcmp(verb, "EXIT") == 0 ? VERB_EXIT : VERB_QUIT;
        return PARSE_VALID;
    }
    if (strcmp(verb, "REGISTER") != 0 && strcmp(verb, "UPDATE") != 0 &&
        strcmp(verb, "REMOVE") != 0 && strcmp(verb, "ROLLBACK") != 0 &&
        strcmp(verb, "FILTER") != 0 && strcmp(verb, "LEADERBOARD") != 0 &&
        strcmp(verb, "REPORT") != 0) {
        *error = "UNKNOWN";
        return PARSE_INVALID;
    }
    if (strcmp(verb, "REPORT") == 0 && count == 1) {
        request->verb = VERB_REPORT;
        return PARSE_VALID;
    }
    if (strcmp(verb, "ROLLBACK") == 0 && count == 1) {
        request->verb = VERB_ROLLBACK;
        return PARSE_VALID;
    }
    Fields fields;
    if (!decode_fields(tokens, count, 1, &fields, error)) return PARSE_INVALID;
    KeySpec spec;
    spec.required = NULL;
    spec.required_count = 0;
    spec.optional = NULL;
    spec.optional_count = 0;
    if (strcmp(verb, "REGISTER") == 0) {
        request->verb = VERB_REGISTER;
        spec.required = register_keys;
        spec.required_count = 5;
        if (!check_keys(&fields, &spec, error)) return PARSE_INVALID;
        if (!parse_id(field_get(&fields, "id"), request->id, error)) return PARSE_INVALID;
        if (!parse_i64(field_get(&fields, "cpu"), 0, 1000000, &request->cpu, error)) return PARSE_INVALID;
        if (!parse_i64(field_get(&fields, "mem"), 0, 1000000, &request->mem, error)) return PARSE_INVALID;
        if (!parse_i64(field_get(&fields, "io"), 0, 1000000, &request->io, error)) return PARSE_INVALID;
        if (!parse_i64(field_get(&fields, "calls"), 1, 100000, &request->calls, error)) return PARSE_INVALID;
        return PARSE_VALID;
    }
    if (strcmp(verb, "UPDATE") == 0) {
        request->verb = VERB_UPDATE;
        spec.required = update_keys;
        spec.required_count = 3;
        if (!check_keys(&fields, &spec, error)) return PARSE_INVALID;
        strncpy(request->field, field_get(&fields, "field"), 7);
        int64_t high = 0;
        if (!field_high(request->field, &high)) {
            *error = "ARG";
            return PARSE_INVALID;
        }
        if (!parse_id(field_get(&fields, "id"), request->id, error)) return PARSE_INVALID;
        if (!parse_i64(field_get(&fields, "value"), high == 100000 ? 1 : 0,
                       high, &request->value, error)) return PARSE_INVALID;
        return PARSE_VALID;
    }
    if (strcmp(verb, "REMOVE") == 0) {
        request->verb = VERB_REMOVE;
        spec.required = remove_keys;
        spec.required_count = 1;
        if (!check_keys(&fields, &spec, error)) return PARSE_INVALID;
        if (!parse_id(field_get(&fields, "id"), request->id, error)) return PARSE_INVALID;
        return PARSE_VALID;
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        request->verb = VERB_ROLLBACK;
        spec.optional = rollback_optional;
        spec.optional_count = 1;
        if (!check_keys(&fields, &spec, error)) return PARSE_INVALID;
        const char *steps = field_get(&fields, "steps");
        if (steps != NULL && !parse_i64(steps, 1, 1000, &request->steps, error)) return PARSE_INVALID;
        return PARSE_VALID;
    }
    if (strcmp(verb, "FILTER") == 0) {
        request->verb = VERB_FILTER;
        spec.required = filter_keys;
        spec.required_count = 3;
        spec.optional = filter_optional;
        spec.optional_count = 2;
        if (!check_keys(&fields, &spec, error)) return PARSE_INVALID;
        strncpy(request->field, field_get(&fields, "field"), 7);
        int64_t high = 0;
        if (!field_high(request->field, &high)) {
            *error = "ARG";
            return PARSE_INVALID;
        }
        const char *sort = field_get(&fields, "sort");
        if (sort != NULL) strncpy(request->sort, sort, 7);
        int64_t sort_high = 0;
        if (strcmp(request->sort, "id") != 0 && !field_high(request->sort, &sort_high)) {
            *error = "ARG";
            return PARSE_INVALID;
        }
        if (!parse_i64(field_get(&fields, "min"), 0, high, &request->minv, error)) return PARSE_INVALID;
        if (!parse_i64(field_get(&fields, "max"), 0, high, &request->maxv, error)) return PARSE_INVALID;
        if (request->minv > request->maxv) {
            *error = "RANGE";
            return PARSE_INVALID;
        }
        const char *top = field_get(&fields, "top");
        if (top != NULL && !parse_i64(top, 1, 100, &request->top, error)) return PARSE_INVALID;
        return PARSE_VALID;
    }
    if (strcmp(verb, "LEADERBOARD") == 0) {
        request->verb = VERB_LEADERBOARD;
        spec.required = board_keys;
        spec.required_count = 2;
        if (!check_keys(&fields, &spec, error)) return PARSE_INVALID;
        strncpy(request->metric, field_get(&fields, "metric"), 7);
        int64_t high = 0;
        if (strcmp(request->metric, "total") != 0 && !field_high(request->metric, &high)) {
            *error = "ARG";
            return PARSE_INVALID;
        }
        if (!parse_i64(field_get(&fields, "top"), 1, 100, &request->top, error)) return PARSE_INVALID;
        return PARSE_VALID;
    }
    request->verb = VERB_REPORT;
    spec.optional = report_optional;
    spec.optional_count = 1;
    if (!check_keys(&fields, &spec, error)) return PARSE_INVALID;
    const char *id = field_get(&fields, "id");
    request->has_id = id != NULL;
    if (id != NULL && !parse_id(id, request->id, error)) return PARSE_INVALID;
    return PARSE_VALID;
}
