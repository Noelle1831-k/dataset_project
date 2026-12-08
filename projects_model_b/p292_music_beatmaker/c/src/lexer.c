#include "common.h"
#include <stdarg.h>

const char *status_name(StatusCode code) {
    switch (code) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUP_KEY: return "DUP_KEY";
        case ST_MISSING: return "MISSING";
        case ST_BAD_INT: return "BAD_INT";
        case ST_RANGE: return "RANGE";
        case ST_BAD_ID: return "BAD_ID";
        case ST_BAD_CHOICE: return "BAD_CHOICE";
        case ST_BAD_VERB: return "BAD_VERB";
        case ST_EXISTS: return "EXISTS";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY_STEP: return "EMPTY_STEP";
        case ST_BAD_FIELD: return "BAD_FIELD";
        case ST_INTERNAL: return "INTERNAL";
        default: return "OK";
    }
}

void lines_reset(Lines *lines) { lines->count = 0; }

void lines_add(Lines *lines, const char *format, ...) {
    if (lines->count >= OUT_MAX) return;
    va_list args;
    va_start(args, format);
    vsnprintf(lines->text[lines->count], LINE_CAP, format, args);
    va_end(args);
    lines->count += 1;
}

bool fields_has(const Fields *fields, const char *key) {
    for (int index = 0; index < fields->count; ++index) {
        if (strcmp(fields->items[index].key, key) == 0) return true;
    }
    return false;
}

const char *fields_get(const Fields *fields, const char *key) {
    for (int index = 0; index < fields->count; ++index) {
        if (strcmp(fields->items[index].key, key) == 0) return fields->items[index].value;
    }
    return NULL;
}

StatusCode lex_tokenize(const char *raw, char tokens[MAX_TOKENS][TOKEN_CAP], int *count) {
    const char *cursor = raw;
    *count = 0;
    while (*cursor != '\0') {
        cursor += strspn(cursor, " \t\r\n");
        if (*cursor == '\0') break;
        size_t length = strcspn(cursor, " \t\r\n");
        if (length >= TOKEN_CAP || *count >= MAX_TOKENS) return ST_SYNTAX;
        memcpy(tokens[*count], cursor, length);
        tokens[*count][length] = '\0';
        *count += 1;
        cursor += length;
    }
    return ST_OK;
}

static StatusCode decode_fields(char tokens[MAX_TOKENS][TOKEN_CAP], int count, Fields *fields) {
    fields->count = 0;
    for (int index = 1; index < count; ++index) {
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) return ST_SYNTAX;
        if (equals == tokens[index] || equals[1] == '\0') return ST_SYNTAX;
        if (fields->count >= FIELD_MAX) return ST_SYNTAX;
        size_t key_length = (size_t)(equals - tokens[index]);
        if (key_length >= KEY_CAP || strlen(equals + 1) >= VALUE_CAP) return ST_SYNTAX;
        Field *field = &fields->items[fields->count];
        memcpy(field->key, tokens[index], key_length);
        field->key[key_length] = '\0';
        snprintf(field->value, VALUE_CAP, "%s", equals + 1);
        for (int prior = 0; prior < fields->count; ++prior) {
            if (strcmp(fields->items[prior].key, field->key) == 0) return ST_DUP_KEY;
        }
        fields->count += 1;
    }
    return ST_OK;
}

StatusCode lex_parse_line(const char *raw, Request *request, int *blank) {
    static const char *verbs[] = {
        "DEFINE", "PLACE", "REMOVE", "CONFIG", "FILTER", "ROLLBACK", "REPORT",
        "EXIT", "QUIT",
    };
    char tokens[MAX_TOKENS][TOKEN_CAP];
    int count = 0;
    memset(request, 0, sizeof(*request));
    *blank = 0;
    StatusCode status = lex_tokenize(raw, tokens, &count);
    if (status != ST_OK) return status;
    if (count == 0) {
        *blank = 1;
        return ST_OK;
    }
    if (strlen(tokens[0]) >= sizeof(request->verb)) return ST_BAD_VERB;
    for (size_t index = 0; tokens[0][index] != '\0'; ++index) {
        request->verb[index] = (char)toupper((unsigned char)tokens[0][index]);
    }
    request->verb[strlen(tokens[0])] = '\0';
    bool known = false;
    for (int index = 0; index < 9; ++index) {
        if (strcmp(request->verb, verbs[index]) == 0) known = true;
    }
    if (!known) return ST_BAD_VERB;
    return decode_fields(tokens, count, &request->fields);
}

StatusCode lex_int(const Fields *fields, const char *key, int low, int high, bool required,
                   int *value, bool *present) {
    const char *text = fields_get(fields, key);
    *present = text != NULL;
    if (text == NULL) return required ? ST_MISSING : ST_OK;
    if (*text == '\0') return ST_BAD_INT;
    long long parsed = 0;
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) return ST_BAD_INT;
        if (parsed > 1000000) return ST_RANGE;
        parsed = parsed * 10 + (*cursor - '0');
    }
    if (parsed < low || parsed > high) return ST_RANGE;
    *value = (int)parsed;
    return ST_OK;
}

StatusCode lex_word(const Fields *fields, const char *key, bool required, const char **value,
                    bool *present) {
    const char *text = fields_get(fields, key);
    *present = text != NULL;
    if (text == NULL) return required ? ST_MISSING : ST_OK;
    if (*text == '\0' || strlen(text) > 48) return ST_BAD_ID;
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        if (!isalnum((unsigned char)*cursor)) return ST_BAD_ID;
    }
    *value = text;
    return ST_OK;
}

StatusCode lex_choice(const Fields *fields, const char *key, const char *const *choices,
                      int choice_count, const char *fallback, const char **value) {
    const char *text = fields_get(fields, key);
    if (text == NULL) {
        if (fallback == NULL) return ST_MISSING;
        *value = fallback;
        return ST_OK;
    }
    for (int index = 0; index < choice_count; ++index) {
        if (strcmp(text, choices[index]) == 0) {
            *value = text;
            return ST_OK;
        }
    }
    return ST_BAD_CHOICE;
}
