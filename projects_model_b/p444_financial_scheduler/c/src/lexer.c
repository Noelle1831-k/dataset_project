#include "common.h"

const char *st_code(StatusCode status)
{
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "E_ARG";
    case ST_NOT_FOUND:
        return "E_NOTFOUND";
    case ST_EMPTY:
        return "E_EMPTY";
    case ST_DUP:
        return "E_DUP";
    case ST_RANGE:
        return "E_RANGE";
    case ST_SYNTAX:
        return "E_SYNTAX";
    case ST_TYPE:
        return "E_TYPE";
    case ST_CMD:
        return "E_CMD";
    }
    return "E_CMD";
}

bool lex_is_comment(const char *line)
{
    size_t index = 0;
    size_t last = strlen(line);
    while (index < last && isspace((unsigned char)line[index])) {
        index += 1;
    }
    while (last > index && isspace((unsigned char)line[last - 1])) {
        last -= 1;
    }
    if (index == last) {
        return true;
    }
    return line[index] == '#';
}

StatusCode lex_tokenize(const char *line, Tokens *tokens)
{
    size_t index = 0;
    tokens->count = 0;
    if (strlen(line) > LEX_LINE_MAX) {
        return ST_SYNTAX;
    }
    while (line[index] != '\0') {
        size_t start;
        size_t length;
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        start = index;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        length = index - start;
        if (length == 0) {
            continue;
        }
        if (tokens->count >= LEX_MAX_TOKENS || length >= LEX_MAX_TOKEN) {
            return ST_SYNTAX;
        }
        memcpy(tokens->items[tokens->count], line + start, length);
        tokens->items[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    if (tokens->count == 0) {
        return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode lex_split_pair(const char *token, Pair *pair)
{
    const char *eq = strchr(token, '=');
    size_t key_len;
    size_t value_len;
    size_t index;
    if (eq == NULL || eq == token || eq[1] == '\0' || strchr(eq + 1, '=') != NULL) {
        return ST_SYNTAX;
    }
    key_len = (size_t)(eq - token);
    value_len = strlen(eq + 1);
    if (key_len >= LEX_MAX_TOKEN || value_len >= LEX_MAX_TOKEN) {
        return ST_SYNTAX;
    }
    for (index = 0; index < key_len; index += 1) {
        if (token[index] < 'a' || token[index] > 'z') {
            return ST_SYNTAX;
        }
    }
    for (index = 0; index < value_len; index += 1) {
        unsigned char raw = (unsigned char)eq[1 + index];
        if (raw < 32 || raw > 126) {
            return ST_SYNTAX;
        }
    }
    memcpy(pair->key, token, key_len);
    pair->key[key_len] = '\0';
    memcpy(pair->value, eq + 1, value_len);
    pair->value[value_len] = '\0';
    return ST_OK;
}

bool pairs_has(const Pairs *pairs, const char *key)
{
    int index;
    for (index = 0; index < pairs->count; index += 1) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *pairs_get(const Pairs *pairs, const char *key)
{
    int index;
    for (index = 0; index < pairs->count; index += 1) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return pairs->items[index].value;
        }
    }
    return NULL;
}

bool pairs_missing(const Pairs *pairs, const char *const *keys, int count)
{
    int index;
    for (index = 0; index < count; index += 1) {
        if (!pairs_has(pairs, keys[index])) {
            return true;
        }
    }
    return false;
}

StatusCode lex_collect_pairs(const Tokens *tokens, int start, Pairs *pairs)
{
    int index;
    pairs->count = 0;
    for (index = start; index < tokens->count; index += 1) {
        Pair pair;
        StatusCode code = lex_split_pair(tokens->items[index], &pair);
        if (code != ST_OK) {
            return code;
        }
        if (pairs_has(pairs, pair.key)) {
            return ST_SYNTAX;
        }
        if (pairs->count >= LEX_MAX_PAIRS) {
            return ST_SYNTAX;
        }
        pairs->items[pairs->count] = pair;
        pairs->count += 1;
    }
    return ST_OK;
}

StatusCode lex_decode_int(const char *text, int64_t *out)
{
    bool negative = text[0] == '-';
    const char *body = negative ? text + 1 : text;
    const char *limit = negative ? "9223372036854775808" : "9223372036854775807";
    const char *normalized = body;
    size_t length;
    unsigned long long magnitude;
    size_t index;
    *out = 0;
    if (text[0] == '\0' || body[0] == '\0') {
        return ST_TYPE;
    }
    for (index = 0; body[index] != '\0'; index += 1) {
        if (body[index] < '0' || body[index] > '9') {
            return ST_TYPE;
        }
    }
    while (normalized[0] == '0' && normalized[1] != '\0') {
        normalized += 1;
    }
    length = strlen(normalized);
    if (length > 19) {
        return ST_RANGE;
    }
    if (length == 19 && strcmp(normalized, limit) > 0) {
        return ST_RANGE;
    }
    magnitude = strtoull(normalized, NULL, 10);
    if (negative) {
        if (magnitude == 9223372036854775808ULL) {
            *out = INT64_MIN;
        } else {
            *out = -(int64_t)magnitude;
        }
    } else {
        *out = (int64_t)magnitude;
    }
    return ST_OK;
}

bool lex_valid_id(const char *text)
{
    size_t index;
    size_t length = strlen(text);
    if (length < 1 || length > DOM_ID_MAX) {
        return false;
    }
    if (!((text[0] >= 'a' && text[0] <= 'z') || (text[0] >= 'A' && text[0] <= 'Z'))) {
        return false;
    }
    for (index = 1; index < length; index += 1) {
        char item = text[index];
        bool letter = (item >= 'a' && item <= 'z') || (item >= 'A' && item <= 'Z');
        bool digit = item >= '0' && item <= '9';
        if (!letter && !digit && item != '_') {
            return false;
        }
    }
    return true;
}

bool lex_valid_name(const char *text)
{
    size_t index;
    size_t length = strlen(text);
    if (length < 1 || length > DOM_NAME_MAX) {
        return false;
    }
    if (!((text[0] >= 'a' && text[0] <= 'z') || (text[0] >= 'A' && text[0] <= 'Z'))) {
        return false;
    }
    for (index = 1; index < length; index += 1) {
        char item = text[index];
        bool letter = (item >= 'a' && item <= 'z') || (item >= 'A' && item <= 'Z');
        bool digit = item >= '0' && item <= '9';
        if (!letter && !digit && item != '_' && item != '-' && item != '.') {
            return false;
        }
    }
    return true;
}
