#include "common.h"

const char *st_name(StatusCode code)
{
    switch (code) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_ID: return "ID";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EXISTS: return "EXISTS";
    case ST_RANGE: return "RANGE";
    case ST_ROLLBACK: return "ROLLBACK_RANGE";
    case ST_EMPTY: return "EMPTY";
    case ST_OK: return "OK";
    default: return "ARG";
    }
}

static bool valid_key(const char *key, size_t length)
{
    if (length == 0 || length >= 24 || !islower((unsigned char)key[0])) return false;
    for (size_t i = 0; i < length; i += 1) {
        if (!islower((unsigned char)key[i]) && !isdigit((unsigned char)key[i]) && key[i] != '_') return false;
    }
    return true;
}

static StatusCode add_field(FieldSet *fields, const char *token)
{
    const char *equal = strchr(token, '=');
    if (equal == NULL || equal == token || equal[1] == '\0' || strchr(equal + 1, '=') != NULL) return ST_SYNTAX;
    if (!valid_key(token, (size_t)(equal - token)) || strlen(equal + 1) >= 32) return ST_BAD_ARG;
    for (int i = 0; i < fields->count; i += 1) {
        if (strncmp(fields->fields[i].key, token, (size_t)(equal - token)) == 0 &&
            fields->fields[i].key[equal - token] == '\0') return ST_BAD_ARG;
    }
    if (fields->count >= MAX_FIELDS) return ST_BAD_ARG;
    Field *field = &fields->fields[fields->count++];
    memcpy(field->key, token, (size_t)(equal - token));
    field->key[equal - token] = '\0';
    snprintf(field->value, sizeof(field->value), "%s", equal + 1);
    return ST_OK;
}

StatusCode lex_parse(const char *line, ParsedLine *out)
{
    const char *cursor = line;
    while (isspace((unsigned char)*cursor)) cursor += 1;
    size_t command_length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (*cursor == '=' || command_length >= sizeof(out->command) - 1) return ST_SYNTAX;
        out->command[command_length++] = (char)toupper((unsigned char)*cursor);
        cursor += 1;
    }
    out->command[command_length] = '\0';
    if (out->command[0] == '\0') return ST_SYNTAX;
    out->args.count = 0;
    for (;;) {
        while (isspace((unsigned char)*cursor)) cursor += 1;
        if (*cursor == '\0') break;
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor += 1;
        char token[64];
        const size_t length = (size_t)(cursor - start);
        if (length >= sizeof(token)) return ST_BAD_ARG;
        memcpy(token, start, length);
        token[length] = '\0';
        const StatusCode status = add_field(&out->args, token);
        if (status != ST_OK) return status;
    }
    return ST_OK;
}

const char *lex_get(const FieldSet *fields, const char *key)
{
    for (int i = 0; i < fields->count; i += 1) {
        if (strcmp(fields->fields[i].key, key) == 0) return fields->fields[i].value;
    }
    return NULL;
}

StatusCode lex_reject_unknown(const FieldSet *fields, const char *const allowed[], int count)
{
    for (int i = 0; i < fields->count; i += 1) {
        bool known = false;
        for (int j = 0; j < count; j += 1) known = known || strcmp(fields->fields[i].key, allowed[j]) == 0;
        if (!known) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
    if (text == NULL || *text == '\0' || *text == '+') return ST_BAD_ARG;
    size_t i = text[0] == '-' ? 1 : 0;
    if (text[i] == '\0') return ST_BAD_ARG;
    int64_t value = 0;
    for (; text[i] != '\0'; i += 1) {
        if (!isdigit((unsigned char)text[i])) return ST_BAD_ARG;
        if (value > 1000000000000LL) return ST_RANGE;
        value = value * 10 + (text[i] - '0');
    }
    if (text[0] == '-') value = -value;
    if (value < low || value > high) return ST_RANGE;
    *out = value;
    return ST_OK;
}

StatusCode lex_id(const char *text, char out[17])
{
    if (text == NULL || !islower((unsigned char)text[0]) || strlen(text) > 16) return ST_ID;
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        if (!islower((unsigned char)text[i]) && !isdigit((unsigned char)text[i]) && text[i] != '_') return ST_ID;
    }
    snprintf(out, 17, "%s", text);
    return ST_OK;
}

StatusCode lex_choice(const char *text, const char *const choices[], int count, char out[16])
{
    for (int i = 0; i < count; i += 1) {
        if (text != NULL && strcmp(text, choices[i]) == 0) {
            snprintf(out, 16, "%s", text);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
