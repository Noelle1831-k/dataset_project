#include "common.h"

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_RANGE: return "RANGE";
        case ST_STATE: return "STATE";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_SYNTAX: return "SYNTAX";
    }
    return "STATE";
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t index = 0;
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (text[0] == '+' || text[0] == '-') {
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    for (size_t at = index; text[at] != '\0'; at++) {
        if (!isdigit((unsigned char)text[at])) {
            return ST_BAD_ARG;
        }
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return ST_BAD_ARG;
    }
    if (parsed < low || parsed > high) {
        return ST_RANGE;
    }
    *out = (int64_t)parsed;
    return ST_OK;
}

StatusCode lex_decode_name(const char *text, size_t limit, char *out, size_t cap) {
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    size_t length = strlen(text);
    if (length == 0 || length > limit || length >= cap) {
        return ST_BAD_ARG;
    }
    for (size_t at = 0; at < length; at++) {
        if (text[at] < 'a' || text[at] > 'z') {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

const char *lex_fields_get(const Fields *fields, const char *key) {
    for (int at = 0; at < fields->count; at++) {
        if (strcmp(fields->items[at].key, key) == 0) {
            return fields->items[at].value;
        }
    }
    return NULL;
}

bool lex_fields_only(const Fields *fields, const char *const *keys, int count) {
    if (fields->count != count) {
        return false;
    }
    for (int at = 0; at < count; at++) {
        if (lex_fields_get(fields, keys[at]) == NULL) {
            return false;
        }
    }
    return true;
}

bool lex_fields_subset(const Fields *fields, const char *const *keys, int count) {
    for (int at = 0; at < fields->count; at++) {
        bool found = false;
        for (int other = 0; other < count; other++) {
            if (strcmp(fields->items[at].key, keys[other]) == 0) {
                found = true;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

static bool key_is_valid(const char *key) {
    if (key[0] == '\0') {
        return false;
    }
    for (int at = 0; key[at] != '\0'; at++) {
        char ch = key[at];
        if (!(ch >= 'a' && ch <= 'z') && !(ch >= '0' && ch <= '9') && ch != '_') {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_line(const char *line, ParsedLine *out) {
    char work[LINE_CAP];
    memset(out, 0, sizeof(*out));
    if (strlen(line) >= sizeof(work)) {
        return ST_BAD_ARG;
    }
    snprintf(work, sizeof(work), "%s", line);
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) {
        return ST_OK;
    }
    if (strlen(token) >= FIELD_KEY) {
        return ST_SYNTAX;
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    for (int at = 0; out->command[at] != '\0'; at++) {
        char upper = (char)toupper((unsigned char)out->command[at]);
        if (upper != out->command[at]) {
            return ST_SYNTAX;
        }
    }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        const char *key = token;
        const char *value = equals + 1;
        if (value[0] == '\0' || !key_is_valid(key)
            || strlen(key) >= FIELD_KEY || strlen(value) >= FIELD_VALUE
            || out->fields.count >= MAX_FIELDS) {
            return ST_BAD_ARG;
        }
        if (lex_fields_get(&out->fields, key) != NULL) {
            return ST_BAD_ARG;
        }
        Field *field = &out->fields.items[out->fields.count];
        snprintf(field->key, sizeof(field->key), "%s", key);
        snprintf(field->value, sizeof(field->value), "%s", value);
        out->fields.count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}
