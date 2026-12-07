#include "common.h"

static const char *SPORTS[] = {"basketball", "football", "baseball", "hockey"};
static const char *ROLES[] = {
    "guard", "forward", "center", "pitcher", "catcher",
    "goalie", "defender", "striker", "winger", "quarterback"
};
static const int SPORT_COUNT = 4;
static const int ROLE_COUNT = 10;

StatusCode lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int *count)
{
    int used = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index++;
        }
        if (line[index] == '\0') {
            break;
        }
        if (used >= MAX_TOKENS) {
            return ST_BAD_SYNTAX;
        }
        size_t length = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (length + 1 >= MAX_TOKEN) {
                return ST_BAD_TYPE;
            }
            tokens[used][length++] = line[index++];
        }
        tokens[used][length] = '\0';
        used++;
    }
    *count = used;
    return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *value)
{
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_TYPE;
    }
    size_t index = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (text[index] == '\0') {
        return ST_BAD_TYPE;
    }
    bool negative = text[0] == '-';
    int64_t magnitude = 0;
    bool overflow = false;
    for (; text[index] != '\0'; index++) {
        if (!isdigit((unsigned char)text[index])) {
            return ST_BAD_TYPE;
        }
        int64_t digit = text[index] - '0';
        if (magnitude > (INT64_MAX - digit) / 10) {
            overflow = true;
        } else {
            magnitude = magnitude * 10 + digit;
        }
    }
    if (overflow) {
        return ST_RANGE;
    }
    int64_t signed_value = negative ? -magnitude : magnitude;
    if (signed_value < low || signed_value > high) {
        return ST_RANGE;
    }
    *value = signed_value;
    return ST_OK;
}

StatusCode lex_parse_word(const char *text, size_t low, size_t high, char *word)
{
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_TYPE;
    }
    for (size_t index = 0; text[index] != '\0'; index++) {
        if (!isalnum((unsigned char)text[index])) {
            return ST_BAD_TYPE;
        }
    }
    size_t length = strlen(text);
    if (length < low || length > high) {
        return ST_RANGE;
    }
    if (length >= MAX_TOKEN) {
        return ST_RANGE;
    }
    strcpy(word, text);
    return ST_OK;
}

static bool contains(const char *text, const char **values, int count)
{
    for (int index = 0; index < count; index++) {
        if (strcmp(text, values[index]) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode lex_require_sport(const char *text)
{
    return contains(text, SPORTS, SPORT_COUNT) ? ST_OK : ST_UNKNOWN;
}

StatusCode lex_require_role(const char *text)
{
    return contains(text, ROLES, ROLE_COUNT) ? ST_OK : ST_UNKNOWN;
}
