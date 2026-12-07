#include "common.h"

StatusCode lex_tokenize_line(const char *line, LexLine *out)
{
    const char *cursor = line;
    out->count = 0;
    out->overflow = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t length = (size_t)(cursor - start);
        if (out->count >= TOKEN_LIMIT || length >= TOKEN_MAX) {
            out->overflow = 1;
            return ST_SYNTAX;
        }
        memcpy(out->token[out->count], start, length);
        out->token[out->count][length] = '\0';
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_parse_i64(const char *token, int64_t low, int64_t high, int64_t *out)
{
    if (token == NULL || token[0] == '\0') {
        return ST_SYNTAX;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (token[start] == '\0') {
        return ST_SYNTAX;
    }
    for (size_t i = start; token[i] != '\0'; i++) {
        if (!isdigit((unsigned char)token[i])) {
            return ST_SYNTAX;
        }
    }
    const char *digits = token + start;
    if ((strlen(digits) > 1 && digits[0] == '0') || (negative && strcmp(digits, "0") == 0)) {
        return ST_SYNTAX;
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(token, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return ST_BAD_ARG;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = (int64_t)value;
    return ST_OK;
}

StatusCode lex_parse_id(const char *token, char output[ID_MAX + 1])
{
    size_t length = strlen(token);
    if (length < 1 || length > ID_MAX) {
        return ST_BAD_ARG;
    }
    if (!isalnum((unsigned char)token[0]) || (unsigned char)token[0] > 127) {
        return ST_BAD_ARG;
    }
    for (size_t i = 1; i < length; i++) {
        unsigned char ch = (unsigned char)token[i];
        if (ch > 127 || (!isalnum(ch) && ch != '_' && ch != '-')) {
            return ST_BAD_ARG;
        }
    }
    memcpy(output, token, length + 1);
    return ST_OK;
}

StatusCode lex_parse_targets(const char *token, int64_t *targets, int *count, int max_count)
{
    int parts = 1;
    for (const char *cursor = token; *cursor != '\0'; cursor++) {
        if (*cursor == ',') {
            parts++;
        }
    }
    if (parts > max_count) {
        return ST_BAD_ARG;
    }
    int found = 0;
    const char *start = token;
    while (true) {
        const char *comma = strchr(start, ',');
        size_t length = comma == NULL ? strlen(start) : (size_t)(comma - start);
        if (length == 0 || length >= TOKEN_MAX) {
            return ST_SYNTAX;
        }
        char part[TOKEN_MAX];
        memcpy(part, start, length);
        part[length] = '\0';
        int64_t value = 0;
        StatusCode status = lex_parse_i64(part, 1, TARGET_MAX, &value);
        if (status != ST_OK) {
            return status;
        }
        targets[found] = value;
        found++;
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }
    *count = found;
    return ST_OK;
}

static int filter_key_index(const char *key)
{
    if (strcmp(key, "status") == 0) return 0;
    if (strcmp(key, "min") == 0) return 1;
    if (strcmp(key, "max") == 0) return 2;
    if (strcmp(key, "sort") == 0) return 3;
    if (strcmp(key, "dir") == 0) return 4;
    if (strcmp(key, "limit") == 0) return 5;
    return -1;
}

StatusCode lex_parse_filters(char **tokens, int count, FilterSpec *spec)
{
    bool seen[6] = {false, false, false, false, false, false};
    char *values[6] = {NULL, NULL, NULL, NULL, NULL, NULL};
    for (int i = 0; i < count; i++) {
        char *equals = strchr(tokens[i], '=');
        if (equals == NULL || equals == tokens[i] || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        char *key = tokens[i];
        char *value = equals + 1;
        int index = filter_key_index(key);
        if (index < 0) {
            return ST_BAD_ARG;
        }
        if (seen[index]) {
            return ST_SYNTAX;
        }
        seen[index] = true;
        values[index] = value;
    }
    spec->has_status = false;
    spec->status = QS_ACTIVE;
    spec->min_reward = 0;
    spec->max_reward = REWARD_MAX;
    spec->sort_key = SORT_ID;
    spec->direction = DIR_ASC;
    spec->limit = LIMIT_MAX;
    if (seen[0]) {
        if (strcmp(values[0], "ACTIVE") == 0) spec->status = QS_ACTIVE;
        else if (strcmp(values[0], "READY") == 0) spec->status = QS_READY;
        else if (strcmp(values[0], "COMPLETED") == 0) spec->status = QS_COMPLETED;
        else return ST_BAD_ARG;
        spec->has_status = true;
    }
    StatusCode status;
    int64_t value = 0;
    if (seen[1]) {
        status = lex_parse_i64(values[1], 0, REWARD_MAX, &value);
        if (status != ST_OK) return status;
        spec->min_reward = value;
    }
    if (seen[2]) {
        status = lex_parse_i64(values[2], 0, REWARD_MAX, &value);
        if (status != ST_OK) return status;
        spec->max_reward = value;
    }
    if (spec->min_reward > spec->max_reward) {
        return ST_BAD_ARG;
    }
    if (seen[3]) {
        if (strcmp(values[3], "id") == 0) spec->sort_key = SORT_ID;
        else if (strcmp(values[3], "reward") == 0) spec->sort_key = SORT_REWARD;
        else if (strcmp(values[3], "progress") == 0) spec->sort_key = SORT_PROGRESS;
        else return ST_BAD_ARG;
    }
    if (seen[4]) {
        if (strcmp(values[4], "asc") == 0) spec->direction = DIR_ASC;
        else if (strcmp(values[4], "desc") == 0) spec->direction = DIR_DESC;
        else return ST_BAD_ARG;
    }
    if (seen[5]) {
        status = lex_parse_i64(values[5], 1, LIMIT_MAX, &value);
        if (status != ST_OK) return status;
        spec->limit = value;
    }
    return ST_OK;
}
