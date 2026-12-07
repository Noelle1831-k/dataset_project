#include "common.h"

void st_set(Status *status, StatusCode code, const char *text) {
    status->status = code;
    snprintf(status->text, sizeof(status->text), "%s", text);
}

bool st_ok(const Status *status) {
    return status->status == ST_OK;
}

bool lex_is_blank(const char *line) {
    if (line == NULL) {
        return true;
    }
    for (const char *cursor = line; *cursor != '\0'; ++cursor) {
        if (!isspace((unsigned char)*cursor)) {
            return false;
        }
    }
    return true;
}

bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out, Status *status) {
    if (text == NULL || *text == '\0') {
        st_set(status, ST_BAD_ARG, "ARG");
        return false;
    }
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        ++cursor;
    }
    if (*cursor == '\0') {
        st_set(status, ST_BAD_ARG, "ARG");
        return false;
    }
    if (*cursor == '0' && cursor[1] != '\0') {
        st_set(status, ST_BAD_ARG, "ARG");
        return false;
    }
    int64_t value = 0;
    for (; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) {
            st_set(status, ST_BAD_ARG, "ARG");
            return false;
        }
        int digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) {
            st_set(status, ST_BAD_ARG, "ARG");
            return false;
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        st_set(status, ST_BAD_ARG, "RANGE");
        return false;
    }
    *out = value;
    return true;
}

bool lex_decode_id(const char *text, Status *status) {
    size_t length = text == NULL ? 0 : strlen(text);
    if (length < 1 || length > 20) {
        st_set(status, ST_BAD_ARG, "ARG");
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            st_set(status, ST_BAD_ARG, "ARG");
            return false;
        }
    }
    return true;
}

bool lex_decode_word(const char *text, Status *status) {
    size_t length = text == NULL ? 0 : strlen(text);
    if (length < 1 || length > 24) {
        st_set(status, ST_BAD_ARG, "ARG");
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        if (text[index] < 'a' || text[index] > 'z') {
            st_set(status, ST_BAD_ARG, "ARG");
            return false;
        }
    }
    return true;
}

bool lex_parse_line(const char *line, ParsedLine *out, Status *status) {
    char work[LINE_CAP];
    snprintf(work, sizeof(work), "%s", line);
    out->field_count = 0;
    char *cursor = work;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        st_set(status, ST_BAD_ARG, "EMPTY");
        return false;
    }
    size_t length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length >= sizeof(out->command) - 1) {
            st_set(status, ST_BAD_ARG, "SYNTAX");
            return false;
        }
        out->command[length++] = (char)toupper((unsigned char)*cursor);
        ++cursor;
    }
    out->command[length] = '\0';
    for (size_t index = 0; index < length; ++index) {
        if (out->command[index] < 'A' || out->command[index] > 'Z') {
            st_set(status, ST_BAD_ARG, "SYNTAX");
            return false;
        }
    }
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->field_count >= MAX_FIELDS) {
            st_set(status, ST_BAD_ARG, "SYNTAX");
            return false;
        }
        char token[64];
        size_t token_length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (token_length >= sizeof(token) - 1) {
                st_set(status, ST_BAD_ARG, "SYNTAX");
                return false;
            }
            token[token_length++] = *cursor++;
        }
        token[token_length] = '\0';
        char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            st_set(status, ST_BAD_ARG, "SYNTAX");
            return false;
        }
        *equals = '\0';
        const char *key = token;
        const char *value = equals + 1;
        if (*key == '\0' || *value == '\0' || strlen(key) >= sizeof(out->fields[0].key) ||
            strlen(value) >= sizeof(out->fields[0].value)) {
            st_set(status, ST_BAD_ARG, "SYNTAX");
            return false;
        }
        for (const char *scan = key; *scan != '\0'; ++scan) {
            if (*scan < 'a' || *scan > 'z') {
                st_set(status, ST_BAD_ARG, "SYNTAX");
                return false;
            }
        }
        for (int prior = 0; prior < out->field_count; ++prior) {
            if (strcmp(out->fields[prior].key, key) == 0) {
                st_set(status, ST_BAD_ARG, "DUPLICATE");
                return false;
            }
        }
        Field *field = &out->fields[out->field_count++];
        snprintf(field->key, sizeof(field->key), "%s", key);
        snprintf(field->value, sizeof(field->value), "%s", value);
    }
    return true;
}

const char *lex_field(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->field_count; ++index) {
        if (strcmp(line->fields[index].key, key) == 0) {
            return line->fields[index].value;
        }
    }
    return NULL;
}

bool lex_require_keys(const ParsedLine *line, const char **required, int required_count,
                      const char **optional, int optional_count, Status *status) {
    for (int index = 0; index < required_count; ++index) {
        if (lex_field(line, required[index]) == NULL) {
            st_set(status, ST_BAD_ARG, "ARG");
            return false;
        }
    }
    for (int index = 0; index < line->field_count; ++index) {
        const char *key = line->fields[index].key;
        bool allowed = false;
        for (int need = 0; need < required_count; ++need) {
            if (strcmp(key, required[need]) == 0) {
                allowed = true;
            }
        }
        for (int opt = 0; opt < optional_count; ++opt) {
            if (strcmp(key, optional[opt]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            st_set(status, ST_BAD_ARG, "ARG");
            return false;
        }
    }
    return true;
}
