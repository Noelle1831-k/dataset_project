#include "common.h"

char g_error_detail[ERROR_SIZE];

StatusCode err_status(StatusCode code, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vsnprintf(g_error_detail, sizeof(g_error_detail), format, args);
    va_end(args);
    return code;
}

void error_clear(void) {
    g_error_detail[0] = '\0';
}

const char *status_name(StatusCode code) {
    switch (code) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_ROLLBACK: return "ROLLBACK";
        case ST_EMPTY: return "EMPTY";
        default: return "OK";
    }
}

static void copy_token(char *target, size_t cap, const char *start, size_t length) {
    size_t amount = length < cap - 1 ? length : cap - 1;
    memcpy(target, start, amount);
    target[amount] = '\0';
}

StatusCode lex_parse_line(const char *line, Parsed *parsed) {
    const char *cursor = line;
    const char *start;
    size_t length;
    parsed->field_count = 0;
    parsed->command[0] = '\0';
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }
    if (*cursor == '\0') {
        return ST_OK;
    }
    start = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        cursor++;
    }
    copy_token(parsed->command, sizeof(parsed->command), start, (size_t)(cursor - start));
    for (size_t i = 0; parsed->command[i] != '\0'; i++) {
        parsed->command[i] = (char)toupper((unsigned char)parsed->command[i]);
    }
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        length = (size_t)(cursor - start);
        char token[96];
        copy_token(token, sizeof(token), start, length);
        const char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL ||
            equals == token || equals[1] == '\0') {
            return err_status(ST_SYNTAX, "token=%s", token);
        }
        if (parsed->field_count >= FIELD_MAX) {
            return err_status(ST_SYNTAX, "fields=%d", FIELD_MAX);
        }
        Field *field = &parsed->fields[parsed->field_count];
        copy_token(field->key, sizeof(field->key), token, (size_t)(equals - token));
        copy_token(field->value, sizeof(field->value), equals + 1, strlen(equals + 1));
        for (size_t i = 0; field->key[i] != '\0'; i++) {
            field->key[i] = (char)tolower((unsigned char)field->key[i]);
        }
        if (lex_has(parsed, field->key)) {
            return err_status(ST_SYNTAX, "duplicate=%s", field->key);
        }
        parsed->field_count++;
    }
    return ST_OK;
}

const char *lex_get(const Parsed *parsed, const char *key) {
    for (int index = 0; index < parsed->field_count; index++) {
        if (strcmp(parsed->fields[index].key, key) == 0) {
            return parsed->fields[index].value;
        }
    }
    return NULL;
}

bool lex_has(const Parsed *parsed, const char *key) {
    return lex_get(parsed, key) != NULL;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         const char *key, int64_t *value) {
    const char *cursor = text;
    if (*cursor == '-') {
        cursor++;
    }
    if (*cursor == '\0') {
        return err_status(ST_BAD_ARG, "%s=%s", key, text);
    }
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return err_status(ST_BAD_ARG, "%s=%s", key, text);
        }
        cursor++;
    }
    long long parsed = strtoll(text, NULL, 10);
    if (parsed < low || parsed > high) {
        return err_status(ST_RANGE, "%s=%s", key, text);
    }
    *value = (int64_t)parsed;
    return ST_OK;
}

StatusCode lex_ident(const char *text, const char *key, size_t maximum, char *out) {
    size_t length = strlen(text);
    if (length == 0 || length > maximum) {
        return err_status(ST_BAD_ARG, "%s=%s", key, text);
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return err_status(ST_BAD_ARG, "%s=%s", key, text);
        }
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_require(const Parsed *parsed, const char *names[], int count) {
    for (int index = 0; index < count; index++) {
        if (!lex_has(parsed, names[index])) {
            return err_status(ST_BAD_ARG, "missing=%s", names[index]);
        }
    }
    return ST_OK;
}

StatusCode lex_reject_unknown(const Parsed *parsed, const char *allowed[], int count) {
    for (int index = 0; index < parsed->field_count; index++) {
        bool known = false;
        for (int slot = 0; slot < count; slot++) {
            if (strcmp(parsed->fields[index].key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return err_status(ST_SYNTAX, "key=%s", parsed->fields[index].key);
        }
    }
    return ST_OK;
}
