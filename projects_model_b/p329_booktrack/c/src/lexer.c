#include "common.h"

static bool lex_alpha(const char *text)
{
    size_t i;
    size_t length = strlen(text);
    if (length == 0 || length > MAX_KEY - 1) {
        return false;
    }
    for (i = 0; i < length; ++i) {
        unsigned char code = (unsigned char)text[i];
        if (code > 127 || !isalpha(code)) {
            return false;
        }
    }
    return true;
}

static bool lex_value(const char *text)
{
    size_t i;
    size_t length = strlen(text);
    if (length == 0 || length > MAX_VALUE - 1) {
        return false;
    }
    for (i = 0; i < length; ++i) {
        unsigned char code = (unsigned char)text[i];
        if (isalnum(code) || text[i] == '_' || text[i] == '-' ||
            text[i] == '.' || text[i] == ':') {
            continue;
        }
        return false;
    }
    return true;
}

StatusCode lex_parse(const char *raw, ParsedLine *line)
{
    char text[MAX_LINE];
    char *token;
    size_t length = strlen(raw);
    size_t begin = 0;
    size_t end = length;
    if (length >= MAX_LINE) {
        return ST_SYNTAX;
    }
    memcpy(text, raw, length + 1);
    while (begin < end && isspace((unsigned char)text[begin])) {
        ++begin;
    }
    while (end > begin && isspace((unsigned char)text[end - 1])) {
        --end;
    }
    text[end] = '\0';
    line->command[0] = '\0';
    line->count = 0;
    if (begin == end) {
        return ST_EMPTY;
    }
    token = strtok(text + begin, " \t\r\n");
    if (token == NULL || !lex_alpha(token)) {
        return ST_SYNTAX;
    }
    snprintf(line->command, sizeof(line->command), "%s", token);
    for (begin = 0; line->command[begin] != '\0'; ++begin) {
        line->command[begin] = (char)toupper((unsigned char)line->command[begin]);
    }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *equal;
        int index = line->count;
        int prior;
        if (index >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        equal = strchr(token, '=');
        if (equal == NULL || equal == token) {
            return ST_SYNTAX;
        }
        *equal = '\0';
        if (!lex_alpha(token) || !lex_value(equal + 1)) {
            return ST_SYNTAX;
        }
        for (prior = 0; prior < index; ++prior) {
            if (strcmp(line->keys[prior], token) == 0) {
                return ST_SYNTAX;
            }
        }
        snprintf(line->keys[index], MAX_KEY, "%s", token);
        snprintf(line->vals[index], MAX_VALUE, "%s", equal + 1);
        line->count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

const char *lex_get(const ParsedLine *line, const char *key)
{
    int i;
    for (i = 0; i < line->count; ++i) {
        if (strcmp(line->keys[i], key) == 0) {
            return line->vals[i];
        }
    }
    return NULL;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *value)
{
    size_t i = 0;
    bool negative = false;
    int64_t parsed = 0;
    if (text[0] == '-') {
        negative = true;
        i = 1;
    }
    if (text[i] == '\0') {
        return ST_RANGE;
    }
    for (; text[i] != '\0'; ++i) {
        int digit;
        if (text[i] < '0' || text[i] > '9') {
            return ST_RANGE;
        }
        digit = text[i] - '0';
        if (parsed > (INT64_MAX - digit) / 10) {
            return ST_RANGE;
        }
        parsed = parsed * 10 + digit;
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return ST_RANGE;
    }
    *value = parsed;
    return ST_OK;
}

int lex_choice_index(const char *text, const char *const *choices, int count)
{
    int i;
    for (i = 0; i < count; ++i) {
        if (strcmp(text, choices[i]) == 0) {
            return i;
        }
    }
    return -1;
}
