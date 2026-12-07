#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
    case ST_BAD_ARG: return "E_ARG";
    case ST_NOT_FOUND: return "E_NOT_FOUND";
    case ST_EMPTY: return "E_EMPTY";
    case ST_DUP: return "E_DUP";
    case ST_SYNTAX: return "E_SYNTAX";
    case ST_TYPE: return "E_TYPE";
    case ST_INTERNAL: return "E_INTERNAL";
    default: return "E_INTERNAL";
    }
}

static bool next_word(const char **cursor, char *out, size_t capacity) {
    const char *p = *cursor;
    while (*p != '\0' && isspace((unsigned char)*p)) p++;
    if (*p == '\0') {
        *cursor = p;
        return false;
    }
    size_t length = 0;
    while (*p != '\0' && !isspace((unsigned char)*p)) {
        if (length + 1 >= capacity) {
            while (*p != '\0' && !isspace((unsigned char)*p)) p++;
            *cursor = p;
            return false;
        }
        out[length++] = *p++;
    }
    out[length] = '\0';
    *cursor = p;
    return true;
}

StatusCode lex_parse(const char *line, ParsedLine *out, bool *present) {
    char token[256];
    const char *cursor = line;
    out->field_count = 0;
    *present = false;
    if (!next_word(&cursor, token, sizeof(token))) return ST_OK;
    if (strlen(token) >= sizeof(out->command)) return ST_SYNTAX;
    size_t index = 0;
    for (; token[index] != '\0'; index++) {
        out->command[index] = (char)toupper((unsigned char)token[index]);
    }
    out->command[index] = '\0';
    *present = true;
    while (next_word(&cursor, token, sizeof(token))) {
        size_t split = 0;
        bool seen_equal = false;
        for (size_t pos = 0; token[pos] != '\0'; pos++) {
            if (token[pos] == '=') {
                if (seen_equal) return ST_SYNTAX;
                seen_equal = true;
                split = pos;
            }
        }
        if (!seen_equal || split == 0 || token[split + 1] == '\0') return ST_SYNTAX;
        if (out->field_count >= 8) return ST_BAD_ARG;
        Field *field = &out->fields[out->field_count];
        if (split >= sizeof(field->key)) return ST_SYNTAX;
        for (size_t pos = 0; pos < split; pos++) {
            if (token[pos] < 'a' || token[pos] > 'z') return ST_SYNTAX;
            field->key[pos] = token[pos];
        }
        field->key[split] = '\0';
        const char *value = token + split + 1;
        if (strlen(value) >= sizeof(field->value)) return ST_BAD_ARG;
        strcpy(field->value, value);
        for (size_t pos = 0; pos < out->field_count; pos++) {
            if (strcmp(out->fields[pos].key, field->key) == 0) return ST_BAD_ARG;
        }
        out->field_count++;
    }
    return ST_OK;
}

const char *lex_value(const ParsedLine *parsed, const char *key) {
    for (size_t index = 0; index < parsed->field_count; index++) {
        if (strcmp(parsed->fields[index].key, key) == 0) return parsed->fields[index].value;
    }
    return NULL;
}

StatusCode lex_require(const ParsedLine *parsed, const char *const *allowed,
                       size_t allowed_count, const char *const *required,
                       size_t required_count) {
    for (size_t index = 0; index < parsed->field_count; index++) {
        bool known = false;
        for (size_t key = 0; key < allowed_count; key++) {
            if (strcmp(parsed->fields[index].key, allowed[key]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) return ST_BAD_ARG;
    }
    for (size_t key = 0; key < required_count; key++) {
        if (lex_value(parsed, required[key]) == NULL) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_int(const ParsedLine *parsed, const char *key, int64_t minimum,
                   int64_t maximum, int64_t *out) {
    const char *raw = lex_value(parsed, key);
    if (raw == NULL) return ST_BAD_ARG;
    size_t start = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    if (raw[start] == '\0') return ST_TYPE;
    int64_t value = 0;
    for (size_t index = start; raw[index] != '\0'; index++) {
        if (!isdigit((unsigned char)raw[index])) return ST_TYPE;
        int digit = raw[index] - '0';
        if (value > (INT64_MAX - digit) / 10) return ST_BAD_ARG;
        value = value * 10 + digit;
    }
    if (raw[0] == '-') value = -value;
    if (value < minimum || value > maximum) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_int_default(const ParsedLine *parsed, const char *key, int64_t minimum,
                           int64_t maximum, int64_t fallback, int64_t *out) {
    if (lex_value(parsed, key) == NULL) {
        *out = fallback;
        return ST_OK;
    }
    return lex_int(parsed, key, minimum, maximum, out);
}

static bool valid_name(const char *value, size_t maximum) {
    size_t length = strlen(value);
    if (length == 0 || length > maximum) return false;
    for (size_t index = 0; index < length; index++) {
        char ch = value[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') return false;
    }
    return true;
}

StatusCode lex_id(const ParsedLine *parsed, char *out, size_t capacity) {
    const char *value = lex_value(parsed, "id");
    if (value == NULL || !valid_name(value, 24) || strlen(value) >= capacity) {
        return ST_BAD_ARG;
    }
    strcpy(out, value);
    return ST_OK;
}

StatusCode lex_category(const ParsedLine *parsed, char *out, size_t capacity) {
    const char *value = lex_value(parsed, "category");
    if (value == NULL || !valid_name(value, 20) || strlen(value) >= capacity) {
        return ST_BAD_ARG;
    }
    strcpy(out, value);
    return ST_OK;
}

StatusCode lex_enum(const ParsedLine *parsed, const char *key,
                    const char *const *choices, size_t choice_count,
                    char *out, size_t capacity) {
    const char *value = lex_value(parsed, key);
    if (value == NULL || strlen(value) >= capacity) return ST_BAD_ARG;
    size_t index = 0;
    for (; value[index] != '\0'; index++) {
        out[index] = (char)tolower((unsigned char)value[index]);
    }
    out[index] = '\0';
    for (size_t choice = 0; choice < choice_count; choice++) {
        if (strcmp(out, choices[choice]) == 0) return ST_OK;
    }
    return ST_BAD_ARG;
}
