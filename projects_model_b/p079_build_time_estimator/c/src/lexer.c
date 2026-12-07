#include "common.h"

static bool build_key(const char *key)
{
    return strcmp(key, "modules") == 0 || strcmp(key, "loc") == 0 ||
           strcmp(key, "complexity") == 0 || strcmp(key, "team") == 0;
}

static StatusCode validate_uint(const char *key, const char *raw)
{
    int64_t value = 0;
    StatusCode status = lex_decode_uint(raw, &value);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(key, "modules") == 0 && (value < 1 || value > 100000)) {
        return ST_BAD_VALUE;
    }
    if (strcmp(key, "loc") == 0 && (value < 0 || value > 10000000)) {
        return ST_BAD_VALUE;
    }
    if (strcmp(key, "complexity") == 0 && (value < 1 || value > 1000)) {
        return ST_BAD_VALUE;
    }
    if (strcmp(key, "team") == 0 && (value < 1 || value > 100000)) {
        return ST_BAD_VALUE;
    }
    return ST_OK;
}

StatusCode lex_split(char *line, char **tokens, int cap, int *count)
{
    int used = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (used >= cap) {
            return ST_BAD_SYNTAX;
        }
        tokens[used++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
        }
    }
    *count = used;
    return ST_OK;
}

StatusCode lex_decode_id(const char *raw, char out[ID_CAP])
{
    size_t length = raw == NULL ? 0 : strlen(raw);
    if (length == 0 || length >= ID_CAP) {
        return ST_INVALID_ID;
    }
    if (!isalpha((unsigned char)raw[0])) {
        return ST_INVALID_ID;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = raw[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return ST_INVALID_ID;
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode lex_decode_uint(const char *raw, int64_t *value)
{
    if (raw == NULL || *raw == '\0') {
        return ST_BAD_VALUE;
    }
    int64_t parsed = 0;
    for (const char *cursor = raw; *cursor != '\0'; ++cursor) {
        if (*cursor < '0' || *cursor > '9') {
            return ST_BAD_VALUE;
        }
        int digit = *cursor - '0';
        if (parsed > (INT64_MAX - digit) / 10) {
            return ST_BAD_VALUE;
        }
        parsed = parsed * 10 + digit;
    }
    *value = parsed;
    return ST_OK;
}

StatusCode lex_decode_assignments(char **tokens, int count, LexFields *fields)
{
    fields->count = 0;
    for (int index = 0; index < count; ++index) {
        const char *token = tokens[index];
        const char *equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0' ||
            strchr(equal + 1, '=') != NULL) {
            return ST_BAD_SYNTAX;
        }
        size_t key_length = (size_t)(equal - token);
        size_t value_length = strlen(equal + 1);
        if (key_length == 0 || key_length >= 32 || value_length >= 64) {
            return ST_BAD_SYNTAX;
        }
        if (fields->count >= MAX_FIELDS) {
            return ST_BAD_SYNTAX;
        }
        LexFields *target = fields;
        int slot = target->count;
        for (size_t pos = 0; pos < key_length; ++pos) {
            target->keys[slot][pos] = (char)tolower((unsigned char)token[pos]);
        }
        target->keys[slot][key_length] = '\0';
        memcpy(target->vals[slot], equal + 1, value_length + 1);
        for (int prior = 0; prior < slot; ++prior) {
            if (strcmp(target->keys[prior], target->keys[slot]) == 0) {
                return ST_DUP_FIELD;
            }
        }
        fields->count += 1;
    }
    return ST_OK;
}

const char *lex_get(const LexFields *fields, const char *key)
{
    for (int index = 0; index < fields->count; ++index) {
        if (strcmp(fields->keys[index], key) == 0) {
            return fields->vals[index];
        }
    }
    return NULL;
}

StatusCode lex_validate_build(LexFields *fields, bool require_all)
{
    for (int index = 0; index < fields->count; ++index) {
        if (!build_key(fields->keys[index])) {
            return ST_BAD_FIELD;
        }
    }
    if (require_all) {
        const char *names[] = {"modules", "loc", "complexity", "team"};
        for (int index = 0; index < 4; ++index) {
            if (lex_get(fields, names[index]) == NULL) {
                return ST_MISSING_FIELD;
            }
        }
    }
    for (int index = 0; index < fields->count; ++index) {
        StatusCode status = validate_uint(fields->keys[index], fields->vals[index]);
        if (status != ST_OK) {
            return status;
        }
    }
    return ST_OK;
}

StatusCode lex_validate_filter(LexFields *fields)
{
    for (int index = 0; index < fields->count; ++index) {
        const char *key = fields->keys[index];
        if (strcmp(key, "status") != 0 && strcmp(key, "min_total") != 0 &&
            strcmp(key, "max_total") != 0 && strcmp(key, "min_team") != 0 &&
            strcmp(key, "max_team") != 0) {
            return ST_BAD_FIELD;
        }
    }
    for (int index = 0; index < fields->count; ++index) {
        if (strcmp(fields->keys[index], "status") == 0) {
            for (char *cursor = fields->vals[index]; *cursor != '\0'; ++cursor) {
                *cursor = (char)toupper((unsigned char)*cursor);
            }
            const char *value = fields->vals[index];
            if (strcmp(value, "FAST") != 0 && strcmp(value, "NORMAL") != 0 &&
                strcmp(value, "SLOW") != 0) {
                return ST_BAD_VALUE;
            }
        } else {
            int64_t ignored = 0;
            StatusCode status = lex_decode_uint(fields->vals[index], &ignored);
            if (status != ST_OK) {
                return status;
            }
        }
    }
    return ST_OK;
}
