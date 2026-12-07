#include "common.h"

static bool lex_digit(char value)
{
    return value >= '0' && value <= '9';
}

bool parse_nonneg(const char *text, int64_t low, int64_t high, int64_t *value)
{
    int64_t parsed;
    size_t index;

    if (text == NULL || *text == '\0') {
        return false;
    }
    parsed = 0;
    for (index = 0; text[index] != '\0'; ++index) {
        int64_t digit;
        if (!lex_digit(text[index])) {
            return false;
        }
        digit = (int64_t)(text[index] - '0');
        if (parsed > (INT64_MAX - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool lex_line(char *line, Args *out, char *error, size_t error_cap)
{
    char *cursor;
    bool first;

    memset(out, 0, sizeof(*out));
    cursor = line;
    first = true;
    while (*cursor != '\0') {
        char token[MAX_TOKEN];
        char *start;
        size_t length;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        length = (size_t)(cursor - start);
        if (length == 0 || length >= MAX_TOKEN || (!first && out->count >= MAX_ARGS)) {
            snprintf(error, error_cap, "BAD_ARG");
            return false;
        }
        memcpy(token, start, length);
        token[length] = '\0';
        if (first) {
            size_t index;
            if (length >= MAX_COMMAND) {
                snprintf(error, error_cap, "BAD_ARG");
                return false;
            }
            for (index = 0; index < length; ++index) {
                out->command[index] = (char)toupper((unsigned char)token[index]);
            }
            out->command[length] = '\0';
            first = false;
        } else {
            char *equals;
            char *last_equals;
            size_t key_length;
            equals = strchr(token, '=');
            last_equals = strrchr(token, '=');
            if (equals == NULL || equals == token || equals != last_equals ||
                equals[1] == '\0') {
                snprintf(error, error_cap, "BAD_ARG");
                return false;
            }
            key_length = (size_t)(equals - token);
            if (key_length == 0 || key_length >= MAX_KEY ||
                strlen(equals + 1) >= MAX_VALUE) {
                snprintf(error, error_cap, "BAD_ARG");
                return false;
            }
            for (size_t index = 0; index < key_length; ++index) {
                out->keys[out->count][index] =
                    (char)tolower((unsigned char)token[index]);
            }
            out->keys[out->count][key_length] = '\0';
            strcpy(out->values[out->count], equals + 1);
            ++out->count;
        }
    }
    if (first) {
        snprintf(error, error_cap, "EMPTY");
        return false;
    }
    return true;
}

const char *args_get(const Args *args, const char *key)
{
    int index;
    for (index = 0; index < args->count; ++index) {
        if (strcmp(args->keys[index], key) == 0) {
            return args->values[index];
        }
    }
    return NULL;
}

bool decode_int(const Args *args, const char *key, bool required,
                int64_t fallback, int64_t low, int64_t high, int64_t *value)
{
    const char *text = args_get(args, key);
    if (text == NULL) {
        if (required) {
            return false;
        }
        *value = fallback;
        return true;
    }
    return parse_nonneg(text, low, high, value);
}

bool only_keys(const Args *args, const char *const *allowed, int allowed_count)
{
    int index;
    int position;
    for (index = 0; index < args->count; ++index) {
        bool found = false;
        for (position = 0; position < allowed_count; ++position) {
            if (strcmp(args->keys[index], allowed[position]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}
