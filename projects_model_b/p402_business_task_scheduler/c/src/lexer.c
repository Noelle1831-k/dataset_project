#include "common.h"

static void copy_bounded(char *out, size_t size, const char *source)
{
    size_t length = strlen(source);
    if (length >= size) {
        length = size - 1;
    }
    memcpy(out, source, length);
    out[length] = '\0';
}

void lex_trim(char *text)
{
    size_t first = 0;
    size_t last = strlen(text);
    while (first < last && isspace((unsigned char)text[first])) {
        ++first;
    }
    while (last > first && isspace((unsigned char)text[last - 1])) {
        --last;
    }
    memmove(text, text + first, last - first);
    text[last - first] = '\0';
}

Lexed lex_decode(const char *line)
{
    Lexed result;
    char text[MAX_LINE + 64];
    char *part;
    char *cursor;
    memset(&result, 0, sizeof(result));
    copy_bounded(text, sizeof(text), line);
    lex_trim(text);
    if (text[0] == '\0') {
        result.error = "EMPTY_LINE";
        return result;
    }
    if (strlen(text) > MAX_LINE) {
        result.error = "SYNTAX";
        return result;
    }
    cursor = text;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    part = text;
    if (*cursor != '\0') {
        *cursor = '\0';
        cursor++;
    }
    if (strcmp(part, "REGISTER") != 0 && strcmp(part, "UPDATE") != 0 &&
        strcmp(part, "ASSIGN") != 0 && strcmp(part, "PROGRESS") != 0 &&
        strcmp(part, "FILTER") != 0 && strcmp(part, "LEADERBOARD") != 0 &&
        strcmp(part, "ROLLBACK") != 0 && strcmp(part, "EXIT") != 0 &&
        strcmp(part, "QUIT") != 0) {
        result.error = "SYNTAX";
        return result;
    }
    copy_bounded(result.command, sizeof(result.command), part);
    while (*cursor != '\0') {
        char *equals;
        char *second;
        Token token;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        part = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
        if (result.ntokens >= MAX_TOKENS) {
            result.error = "ARG";
            return result;
        }
        equals = strchr(part, '=');
        second = equals == NULL ? NULL : strchr(equals + 1, '=');
        if (equals == NULL || equals == part || second != NULL) {
            result.error = "ARG";
            return result;
        }
        *equals = '\0';
        if (strlen(part) > MAX_KEY || strlen(equals + 1) > MAX_RAW) {
            result.error = "ARG";
            return result;
        }
        if (lex_find(&result, part) != NULL) {
            result.error = "ARG";
            return result;
        }
        memset(&token, 0, sizeof(token));
        copy_bounded(token.key, sizeof(token.key), part);
        copy_bounded(token.raw, sizeof(token.raw), equals + 1);
        result.tokens[result.ntokens] = token;
        result.ntokens++;
    }
    return result;
}

const char *lex_find(const Lexed *lexed, const char *key)
{
    int index;
    for (index = 0; index < lexed->ntokens; ++index) {
        if (strcmp(lexed->tokens[index].key, key) == 0) {
            return lexed->tokens[index].raw;
        }
    }
    return NULL;
}

StatusCode lex_require(const Lexed *lexed, const char *const *required, int required_count,
                       const char *const *allowed, int allowed_count)
{
    int index;
    int other;
    for (index = 0; index < required_count; ++index) {
        if (lex_find(lexed, required[index]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    for (index = 0; index < lexed->ntokens; ++index) {
        bool found = false;
        for (other = 0; other < allowed_count; ++other) {
            if (strcmp(lexed->tokens[index].key, allowed[other]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out)
{
    size_t index = 0;
    size_t digits;
    bool negative = false;
    int64_t value = 0;
    if (raw == NULL || raw[0] == '\0') {
        return false;
    }
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        index = 1;
    }
    digits = strlen(raw + index);
    if (digits == 0 || digits > 9) {
        return false;
    }
    while (raw[index] != '\0') {
        if (raw[index] < '0' || raw[index] > '9') {
            return false;
        }
        value = value * 10 + (raw[index] - '0');
        ++index;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_valid_word(const char *raw, int limit)
{
    int index;
    if (raw == NULL || raw[0] == '\0' || (int)strlen(raw) > limit) {
        return false;
    }
    for (index = 0; raw[index] != '\0'; ++index) {
        char ch = raw[index];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
              (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool lex_parse_status(const char *raw)
{
    return strcmp(raw, "PENDING") == 0 || strcmp(raw, "ACTIVE") == 0 ||
           strcmp(raw, "DONE") == 0;
}

const char *err_code(StatusCode status)
{
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        default: return "";
    }
}
