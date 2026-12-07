#include "common.h"

#include <errno.h>

static const char *VERB_NAMES[] = {
    "INCOME", "EXPENSE", "GOAL", "FUND", "REPORT", "LEADERBOARD", "ROLLBACK",
    "EXIT", "QUIT"
};
static const int VERB_COUNT = 9;

const char *st_token(StatusCode code)
{
    switch (code) {
    case ST_OK:
        return "OK";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_TYPE:
        return "TYPE";
    case ST_RANGE:
        return "RANGE";
    case ST_UNKNOWN:
        return "UNKNOWN";
    case ST_DUP:
        return "DUP_ID";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_NO_HISTORY:
        return "NO_HISTORY";
    case ST_EMPTY:
        return "EMPTY";
    }
    return "SYNTAX";
}

static bool verb_shaped(const char *verb)
{
    size_t len = strlen(verb);
    if (len == 0 || len > 24) {
        return false;
    }
    if (verb[0] < 'A' || verb[0] > 'Z') {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        bool upper = verb[i] >= 'A' && verb[i] <= 'Z';
        bool digit = verb[i] >= '0' && verb[i] <= '9';
        if (!upper && !digit) {
            return false;
        }
    }
    return true;
}

static bool key_shaped(const char *key)
{
    size_t len = strlen(key);
    if (len == 0 || len > 15) {
        return false;
    }
    if (key[0] < 'a' || key[0] > 'z') {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        bool lower = key[i] >= 'a' && key[i] <= 'z';
        if (!lower && key[i] != '_') {
            return false;
        }
    }
    return true;
}

static bool known_verb(const char *verb)
{
    for (int i = 0; i < VERB_COUNT; i += 1) {
        if (strcmp(verb, VERB_NAMES[i]) == 0) {
            return true;
        }
    }
    return false;
}

static int count_tokens(const char *line)
{
    int count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        count += 1;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
    }
    return count;
}

bool lex_has_field(const ParsedLine *line, const char *key)
{
    for (int i = 0; i < line->field_count; i += 1) {
        if (strcmp(line->fields[i].key, key) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode lex_parse_line(const char *line, ParsedLine *out)
{
    int token_total = count_tokens(line);
    if (token_total == 0) {
        return ST_EMPTY;
    }
    if (token_total - 1 > MAX_FIELDS) {
        return ST_SYNTAX;
    }
    size_t pos = 0;
    while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
        pos += 1;
    }
    size_t start = pos;
    while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
        pos += 1;
    }
    size_t verb_len = pos - start;
    if (verb_len == 0 || verb_len > 24) {
        return ST_SYNTAX;
    }
    memcpy(out->verb, line + start, verb_len);
    out->verb[verb_len] = '\0';
    if (!verb_shaped(out->verb)) {
        return ST_SYNTAX;
    }
    if (!known_verb(out->verb)) {
        return ST_UNKNOWN;
    }
    out->field_count = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        size_t tstart = pos;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        size_t tlen = pos - tstart;
        const char *eq = memchr(line + tstart, '=', tlen);
        if (eq == NULL) {
            return ST_SYNTAX;
        }
        size_t key_len = (size_t)(eq - (line + tstart));
        size_t value_len = tlen - key_len - 1;
        if (key_len == 0 || key_len > 15) {
            return ST_SYNTAX;
        }
        if (value_len == 0) {
            return ST_SYNTAX;
        }
        if (value_len > MAX_VALUE_LEN) {
            return ST_RANGE;
        }
        char key[16];
        memcpy(key, line + tstart, key_len);
        key[key_len] = '\0';
        if (!key_shaped(key)) {
            return ST_SYNTAX;
        }
        if (lex_has_field(out, key)) {
            return ST_SYNTAX;
        }
        strcpy(out->fields[out->field_count].key, key);
        memcpy(out->fields[out->field_count].value, eq + 1, value_len);
        out->fields[out->field_count].value[value_len] = '\0';
        out->field_count += 1;
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t *out)
{
    if (text == NULL || text[0] == '\0') {
        return ST_TYPE;
    }
    const char *digits = text;
    if (digits[0] == '-') {
        digits += 1;
    }
    if (digits[0] == '\0') {
        return ST_TYPE;
    }
    for (const char *scan = digits; *scan != '\0'; scan += 1) {
        if (!isdigit((unsigned char)*scan)) {
            return ST_TYPE;
        }
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(text, &end, 10);
    if (errno == ERANGE) {
        return ST_RANGE;
    }
    if (end == NULL || end[0] != '\0') {
        return ST_TYPE;
    }
    *out = (int64_t)value;
    return ST_OK;
}

StatusCode lex_need_int(const ParsedLine *line, const char *key, int64_t *out)
{
    for (int i = 0; i < line->field_count; i += 1) {
        if (strcmp(line->fields[i].key, key) == 0) {
            return lex_parse_int(line->fields[i].value, out);
        }
    }
    return ST_SYNTAX;
}

StatusCode lex_opt_int(const ParsedLine *line, const char *key, int64_t *out,
                       bool *present)
{
    *present = false;
    for (int i = 0; i < line->field_count; i += 1) {
        if (strcmp(line->fields[i].key, key) == 0) {
            *present = true;
            return lex_parse_int(line->fields[i].value, out);
        }
    }
    return ST_OK;
}

StatusCode lex_need_str(const ParsedLine *line, const char *key, char *out, size_t cap)
{
    for (int i = 0; i < line->field_count; i += 1) {
        if (strcmp(line->fields[i].key, key) == 0) {
            size_t len = strlen(line->fields[i].value);
            if (len > MAX_VALUE_LEN) {
                return ST_RANGE;
            }
            if (len + 1 > cap) {
                return ST_RANGE;
            }
            memcpy(out, line->fields[i].value, len + 1);
            return ST_OK;
        }
    }
    return ST_SYNTAX;
}

StatusCode lex_opt_str(const ParsedLine *line, const char *key, char *out, size_t cap,
                       bool *present)
{
    *present = false;
    for (int i = 0; i < line->field_count; i += 1) {
        if (strcmp(line->fields[i].key, key) == 0) {
            *present = true;
            size_t len = strlen(line->fields[i].value);
            if (len > MAX_VALUE_LEN) {
                return ST_RANGE;
            }
            if (len + 1 > cap) {
                return ST_RANGE;
            }
            memcpy(out, line->fields[i].value, len + 1);
            return ST_OK;
        }
    }
    return ST_OK;
}

bool lex_reject_extra(const ParsedLine *line, const char *allowed[], int count)
{
    for (int i = 0; i < line->field_count; i += 1) {
        bool accepted = false;
        for (int j = 0; j < count; j += 1) {
            if (strcmp(line->fields[i].key, allowed[j]) == 0) {
                accepted = true;
                break;
            }
        }
        if (!accepted) {
            return false;
        }
    }
    return true;
}
