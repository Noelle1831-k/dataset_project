#include "common.h"

const char *lex_status_code(StatusCode status) {
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "ARG";
    case ST_BAD_RANGE:
        return "RANGE";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EXISTS:
        return "EXISTS";
    case ST_FULL:
        return "FULL";
    case ST_EMPTY:
        return "EMPTY";
    case ST_BAD_COMMAND:
        return "CMD";
    default:
        return "INTERNAL";
    }
}

void lex_tokenize(const char *line, TokenList *out) {
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0' && out->count < MAX_TOKENS) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t length = (size_t)(cursor - start);
        if (length >= MAX_TOKEN_LEN) {
            length = MAX_TOKEN_LEN - 1;
        }
        memcpy(out->tokens[out->count], start, length);
        out->tokens[out->count][length] = '\0';
        out->count++;
    }
}

static bool digits_only(const char *text) {
    if (*text == '\0') {
        return false;
    }
    while (*text != '\0') {
        if (!isdigit((unsigned char)*text)) {
            return false;
        }
        text++;
    }
    return true;
}

StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high,
                         int64_t *value) {
    if (raw == NULL || *raw == '\0') {
        return ST_BAD_ARG;
    }
    const char *digits = raw;
    if (*digits == '+' || *digits == '-') {
        digits++;
    }
    if (!digits_only(digits)) {
        return ST_BAD_ARG;
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(raw, &end, 10);
    if (errno == ERANGE || end == raw || *end != '\0') {
        return ST_BAD_RANGE;
    }
    if ((int64_t)parsed < low || (int64_t)parsed > high) {
        return ST_BAD_RANGE;
    }
    *value = (int64_t)parsed;
    return ST_OK;
}

StatusCode lex_parse_id(const char *raw) {
    if (raw == NULL || *raw == '\0' || strlen(raw) > 24) {
        return ST_BAD_ARG;
    }
    if (!isalpha((unsigned char)raw[0])) {
        return ST_BAD_ARG;
    }
    const char *cursor = raw + 1;
    while (*cursor != '\0') {
        if (!isalnum((unsigned char)*cursor) && *cursor != '_' && *cursor != '-') {
            return ST_BAD_ARG;
        }
        cursor++;
    }
    return ST_OK;
}

StatusCode lex_parse_name(const char *raw) {
    if (raw == NULL || *raw == '\0' || strlen(raw) > 24) {
        return ST_BAD_ARG;
    }
    if (!isalnum((unsigned char)raw[0])) {
        return ST_BAD_ARG;
    }
    const char *cursor = raw + 1;
    while (*cursor != '\0') {
        if (!isalnum((unsigned char)*cursor) && *cursor != '_' && *cursor != '-') {
            return ST_BAD_ARG;
        }
        cursor++;
    }
    return ST_OK;
}

StatusCode lex_parse_pattern(const char *raw, int *steps, int *step_count) {
    int count = 1;
    const char *cursor = raw;
    while (*cursor != '\0') {
        if (*cursor == ',') {
            count++;
        }
        cursor++;
    }
    if (count < 3 || count > MAX_STEPS) {
        return ST_BAD_RANGE;
    }
    cursor = raw;
    int total = 0;
    for (int index = 0; index < count; index++) {
        if (*cursor == '\0' || *cursor == ',') {
            return ST_BAD_ARG;
        }
        int value = 0;
        while (*cursor != '\0' && *cursor != ',') {
            if (!isdigit((unsigned char)*cursor)) {
                return ST_BAD_ARG;
            }
            value = value * 10 + (*cursor - '0');
            if (value > 1000) {
                return ST_BAD_RANGE;
            }
            cursor++;
        }
        if (value < 1 || value > 12) {
            return ST_BAD_RANGE;
        }
        steps[index] = value;
        total += value;
        if (index + 1 < count) {
            if (*cursor != ',') {
                return ST_BAD_ARG;
            }
            cursor++;
        }
    }
    if (total > 48) {
        return ST_BAD_RANGE;
    }
    *step_count = count;
    return ST_OK;
}

StatusCode lex_parse_enum(const char *raw, const char *const *allowed,
                          int allowed_count) {
    for (int index = 0; index < allowed_count; index++) {
        if (strcmp(raw, allowed[index]) == 0) {
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_parse_flag(const char *raw, int *flag) {
    int64_t value = 0;
    StatusCode status = lex_parse_int(raw, 0, 1, &value);
    if (status != ST_OK) {
        return status;
    }
    *flag = (int)value;
    return ST_OK;
}

bool lex_has_field(const FieldSet *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->fields[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get_field(const FieldSet *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->fields[index].key, key) == 0) {
            return fields->fields[index].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_fields(const TokenList *tokens,
                            const char *const *allowed, int allowed_count,
                            FieldSet *out) {
    out->count = 0;
    for (int index = 0; index < tokens->count; index++) {
        const char *token = tokens->tokens[index];
        const char *equal = strchr(token, '=');
        if (equal == NULL || strchr(equal + 1, '=') != NULL) {
            return ST_BAD_ARG;
        }
        size_t key_length = (size_t)(equal - token);
        size_t value_length = strlen(equal + 1);
        if (key_length == 0 || key_length >= MAX_FIELD_KEY || value_length == 0 ||
            value_length >= MAX_FIELD_VALUE) {
            return ST_BAD_ARG;
        }
        if (out->count >= 8) {
            return ST_BAD_ARG;
        }
        memcpy(out->fields[out->count].key, token, key_length);
        out->fields[out->count].key[key_length] = '\0';
        memcpy(out->fields[out->count].value, equal + 1, value_length + 1);
        bool known = false;
        for (int allowed_index = 0; allowed_index < allowed_count; allowed_index++) {
            if (strcmp(out->fields[out->count].key, allowed[allowed_index]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
        for (int prior = 0; prior < out->count; prior++) {
            if (strcmp(out->fields[prior].key, out->fields[out->count].key) == 0) {
                return ST_BAD_ARG;
            }
        }
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_require_fields(const FieldSet *fields,
                              const char *const *names, int name_count) {
    for (int index = 0; index < name_count; index++) {
        if (!lex_has_field(fields, names[index])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
