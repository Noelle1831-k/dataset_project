#include "common.h"

const char *status_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_NO_ROUTE: return "NO_ROUTE";
        case ST_UNKNOWN: return "UNKNOWN_CMD";
    }
    return "ARG";
}

static bool lex_key_ok(const char *text) {
    size_t length = strlen(text);
    size_t index;
    if (length == 0 || length >= LEX_KEY_CAP) return false;
    if (text[0] < 'a' || text[0] > 'z') return false;
    for (index = 0; index < length; index++) {
        char ch = text[index];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

static bool lex_value_ok(const char *text) {
    size_t length = strlen(text);
    size_t index;
    if (length == 0 || length >= LEX_VALUE_CAP) return false;
    for (index = 0; index < length; index++) {
        unsigned char ch = (unsigned char)text[index];
        if (!(isalnum(ch) || ch == '_' || ch == '.' || ch == ':' || ch == '-')) {
            return false;
        }
    }
    return true;
}

int lex_parse(char *text, Line *out) {
    char *token;
    memset(out, 0, sizeof(*out));
    token = strtok(text, " \t\r\n");
    if (token == NULL) return 0;
    if (strlen(token) >= LEX_COMMAND_CAP || strlen(token) > 16) return -1;
    {
        size_t index;
        for (index = 0; token[index] != '\0'; index++) {
            if (token[index] < 'A' || token[index] > 'Z') return -1;
        }
    }
    out->has_command = true;
    snprintf(out->command, sizeof(out->command), "%s", token);
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *marker;
        char key[LEX_KEY_CAP];
        char value[LEX_VALUE_CAP];
        size_t index;
        size_t key_length;
        if (out->field_count >= LEX_MAX_FIELDS) return -1;
        marker = strchr(token, '=');
        if (marker == NULL || marker == token || marker[1] == '\0') return -1;
        key_length = (size_t)(marker - token);
        if (key_length >= LEX_KEY_CAP || strlen(marker + 1) >= LEX_VALUE_CAP) return -1;
        memcpy(key, token, key_length);
        key[key_length] = '\0';
        snprintf(value, sizeof(value), "%s", marker + 1);
        if (!lex_key_ok(key) || !lex_value_ok(value)) return -1;
        for (index = 0; index < out->field_count; index++) {
            if (strcmp(out->fields[index].key, key) == 0) return -1;
        }
        snprintf(out->fields[out->field_count].key, LEX_KEY_CAP, "%s", key);
        snprintf(out->fields[out->field_count].value, LEX_VALUE_CAP, "%s", value);
        out->field_count++;
    }
    return 1;
}

bool lex_has(const Line *line, const char *key) {
    size_t index;
    for (index = 0; index < line->field_count; index++) {
        if (strcmp(line->fields[index].key, key) == 0) return true;
    }
    return false;
}

const char *lex_text(const Line *line, const char *key) {
    size_t index;
    for (index = 0; index < line->field_count; index++) {
        if (strcmp(line->fields[index].key, key) == 0) return line->fields[index].value;
    }
    return NULL;
}

StatusCode lex_int(const Line *line, const char *key, bool required, int64_t fallback,
                   int64_t *out) {
    const char *raw = lex_text(line, key);
    size_t start = 0;
    size_t length;
    size_t index;
    int64_t value = 0;
    bool negative = false;
    if (raw == NULL) {
        if (required) return ST_BAD_ARG;
        *out = fallback;
        return ST_OK;
    }
    if (raw[0] == '-') {
        negative = true;
        start = 1;
    }
    length = strlen(raw) - start;
    if (length == 0 || length > 15) return ST_BAD_ARG;
    for (index = start; raw[index] != '\0'; index++) {
        char ch = raw[index];
        if (ch < '0' || ch > '9') return ST_BAD_ARG;
        value = value * 10 + (int64_t)(ch - '0');
    }
    *out = negative ? -value : value;
    return ST_OK;
}

StatusCode lex_ensure_keys(const Line *line, const char *const *allowed, size_t allowed_count) {
    size_t index;
    size_t allowed_index;
    for (index = 0; index < line->field_count; index++) {
        bool known = false;
        for (allowed_index = 0; allowed_index < allowed_count; allowed_index++) {
            if (strcmp(line->fields[index].key, allowed[allowed_index]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) return ST_SYNTAX;
    }
    return ST_OK;
}
