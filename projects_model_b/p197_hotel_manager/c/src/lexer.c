#include "common.h"

int lex_parse(const char *raw, LexLine *out) {
    const char *cursor = raw;
    out->count = 0;
    out->cmd[0] = '\0';
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return 0;
    }
    size_t command_len = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (command_len + 1 >= KEY_CAP) {
            return -1;
        }
        out->cmd[command_len++] = (char)toupper((unsigned char)*cursor);
        ++cursor;
    }
    out->cmd[command_len] = '\0';
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->count >= FIELD_MAX) {
            return -1;
        }
        const char *key_start = cursor;
        while (*cursor != '\0' && *cursor != '='
               && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor != '=' || cursor == key_start) {
            return -1;
        }
        size_t key_len = (size_t)(cursor - key_start);
        if (key_len + 1 >= KEY_CAP) {
            return -1;
        }
        ++cursor;
        const char *val_start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (*cursor == '=') {
                return -1;
            }
            ++cursor;
        }
        size_t val_len = (size_t)(cursor - val_start);
        if (val_len == 0 || val_len + 1 >= VAL_CAP) {
            return -1;
        }
        for (size_t i = 0; i < key_len; ++i) {
            out->keys[out->count][i] =
                (char)tolower((unsigned char)key_start[i]);
        }
        out->keys[out->count][key_len] = '\0';
        memcpy(out->vals[out->count], val_start, val_len);
        out->vals[out->count][val_len] = '\0';
        for (int i = 0; i < out->count; ++i) {
            if (strcmp(out->keys[i], out->keys[out->count]) == 0) {
                return -1;
            }
        }
        ++out->count;
    }
    return 1;
}

bool lex_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    if (raw == NULL || *raw == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        index = 1;
    }
    if (raw[index] == '\0') {
        return false;
    }
    int64_t value = 0;
    for (; raw[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)raw[index])) {
            return false;
        }
        int digit = raw[index] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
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

bool lex_id_valid(const char *raw) {
    if (raw == NULL) {
        return false;
    }
    size_t length = strlen(raw);
    if (length == 0 || length >= ID_CAP) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (!isalnum((unsigned char)raw[i]) && raw[i] != '_' && raw[i] != '-') {
            return false;
        }
    }
    return true;
}

StatusCode lex_require(const LexLine *line, const char *const names[],
                       int count, const char **values) {
    if (line->count != count) {
        return ST_BAD_ARG;
    }
    for (int i = 0; i < count; ++i) {
        values[i] = NULL;
        for (int k = 0; k < line->count; ++k) {
            if (strcmp(line->keys[k], names[i]) == 0) {
                values[i] = line->vals[k];
                break;
            }
        }
        if (values[i] == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_no_fields(const LexLine *line) {
    return line->count == 0 ? ST_OK : ST_BAD_ARG;
}
