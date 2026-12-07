#include "common.h"

const char *lex_status_code(StatusCode code)
{
    switch (code) {
    case ST_BAD_ARG: return "ARG";
    case ST_UNKNOWN: return "UNKNOWN";
    case ST_MISSING: return "MISSING";
    case ST_RANGE: return "RANGE";
    case ST_NAME: return "NAME";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_ROLLBACK: return "ROLLBACK";
    case ST_LIMIT: return "LIMIT";
    case ST_SYNTAX: return "SYNTAX";
    default: return "INTERNAL";
    }
}

const char *lex_to_upper(char *text)
{
    for (char *cursor = text; *cursor != '\0'; ++cursor) {
        *cursor = (char)toupper((unsigned char)*cursor);
    }
    return text;
}

StatusCode lex_tokenize(char *line, char tokens[][MAX_TOKEN], int *count)
{
    int used = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        if (used >= MAX_TOKENS || strlen(token) >= MAX_TOKEN) {
            return ST_BAD_ARG;
        }
        strcpy(tokens[used], token);
        ++used;
        token = strtok(NULL, " \t\r\n");
    }
    *count = used;
    return ST_OK;
}

StatusCode lex_decode_args(char tokens[][MAX_TOKEN], int token_count, int start,
                           Args *args)
{
    args->count = 0;
    for (int i = start; i < token_count; ++i) {
        const char *token = tokens[i];
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_BAD_ARG;
        }
        size_t key_len = (size_t)(equals - token);
        if (key_len >= 32 || strlen(equals + 1) >= MAX_TOKEN ||
            args->count >= MAX_ARGS) {
            return ST_BAD_ARG;
        }
        for (int j = 0; j < args->count; ++j) {
            if (strlen(args->items[j].key) == key_len &&
                strncmp(args->items[j].key, token, key_len) == 0) {
                return ST_BAD_ARG;
            }
        }
        strncpy(args->items[args->count].key, token, key_len);
        args->items[args->count].key[key_len] = '\0';
        strcpy(args->items[args->count].value, equals + 1);
        ++args->count;
    }
    return ST_OK;
}

const char *lex_arg_get(const Args *args, const char *key)
{
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->items[i].key, key) == 0) {
            return args->items[i].value;
        }
    }
    return NULL;
}

StatusCode lex_validate_args(const Args *args, const char *const allowed[],
                             int allowed_count, const char *const required[],
                             int required_count)
{
    for (int i = 0; i < args->count; ++i) {
        bool known = false;
        for (int j = 0; j < allowed_count; ++j) {
            if (strcmp(args->items[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    for (int i = 0; i < required_count; ++i) {
        if (lex_arg_get(args, required[i]) == NULL) {
            return ST_MISSING;
        }
    }
    return ST_OK;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high,
                          int64_t *out)
{
    if (text == NULL || text[0] == '\0' || text[0] == '+' || strlen(text) > 18) {
        return ST_RANGE;
    }
    const char *digits = text[0] == '-' ? text + 1 : text;
    if (digits[0] == '\0') {
        return ST_RANGE;
    }
    for (const char *cursor = digits; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) {
            return ST_RANGE;
        }
    }
    char *end = NULL;
    int64_t value = strtoll(text, &end, 10);
    if (end == NULL || *end != '\0' || value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_name(const char *text, char out[MAX_NAME + 1])
{
    size_t length = strlen(text);
    if (length == 0 || length > MAX_NAME || text[0] < 'a' || text[0] > 'z') {
        return ST_NAME;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = text[i];
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
                     ch == '_' || ch == '-';
        if (!valid) {
            return ST_NAME;
        }
    }
    strcpy(out, text);
    return ST_OK;
}

StatusCode lex_decode_enum(const char *text, const char *const choices[],
                           int choice_count, int *out)
{
    for (int i = 0; i < choice_count; ++i) {
        if (strcmp(text, choices[i]) == 0) {
            *out = i;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

void lines_init(Lines *lines)
{
    lines->items = NULL;
    lines->count = 0;
    lines->capacity = 0;
}

bool lines_push(Lines *lines, const char *format, ...)
{
    char buffer[LINE_CAPACITY];
    va_list arguments;
    va_start(arguments, format);
    int written = vsnprintf(buffer, sizeof(buffer), format, arguments);
    va_end(arguments);
    if (written < 0 || (size_t)written >= sizeof(buffer)) {
        return false;
    }
    if (lines->count == lines->capacity) {
        int next = lines->capacity == 0 ? 8 : lines->capacity * 2;
        char **grown = realloc(lines->items, (size_t)next * sizeof(char *));
        if (grown == NULL) {
            return false;
        }
        lines->items = grown;
        lines->capacity = next;
    }
    lines->items[lines->count] = malloc((size_t)written + 1);
    if (lines->items[lines->count] == NULL) {
        return false;
    }
    memcpy(lines->items[lines->count], buffer, (size_t)written + 1);
    ++lines->count;
    return true;
}

void lines_free(Lines *lines)
{
    for (int i = 0; i < lines->count; ++i) {
        free(lines->items[i]);
    }
    free(lines->items);
    lines_init(lines);
}
