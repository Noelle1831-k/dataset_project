#include "common.h"

#include <errno.h>

static bool ascii_key_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
}

StatusCode lex_split_line(const char *line, TokenList *out) {
    size_t index = 0;
    out->count = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            ++index;
        }
        if (line[index] == '\0') break;
        size_t start = index;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            ++index;
        }
        size_t length = index - start;
        if (length > LEX_MAX_TOKEN || out->count >= LEX_MAX_TOKENS) {
            return ST_SYNTAX;
        }
        memcpy(out->items[out->count], line + start, length);
        out->items[out->count][length] = '\0';
        ++out->count;
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, i64 low, i64 high, i64 *out) {
    if (text == NULL || text[0] == '\0') return ST_SYNTAX;
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (text[start] == '\0') return ST_SYNTAX;
    for (size_t index = start; text[index] != '\0'; ++index) {
        if (text[index] < '0' || text[index] > '9') return ST_SYNTAX;
    }
    if (strlen(text + start) > 18) return ST_RANGE;
    errno = 0;
    char *end = NULL;
    long long value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0' ||
        value < low || value > high) {
        return ST_RANGE;
    }
    *out = (i64)value;
    return ST_OK;
}

StatusCode lex_parse_kv_list(const TokenList *tokens, int start, KvList *out) {
    out->count = 0;
    for (int index = start; index < tokens->count; ++index) {
        const char *token = tokens->items[index];
        const char *equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0' ||
            strchr(equal + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        size_t key_length = (size_t)(equal - token);
        size_t value_length = strlen(equal + 1);
        if (key_length >= 24 || value_length > LEX_MAX_TOKEN) return ST_SYNTAX;
        char key[24];
        for (size_t pos = 0; pos < key_length; ++pos) {
            key[pos] = (char)tolower((unsigned char)token[pos]);
            if (!ascii_key_char(key[pos])) return ST_SYNTAX;
        }
        key[key_length] = '\0';
        if (lex_kv_index(out, key) >= 0) return ST_BAD_ARG;
        strcpy(out->keys[out->count], key);
        strcpy(out->values[out->count], equal + 1);
        ++out->count;
    }
    return ST_OK;
}

int lex_kv_index(const KvList *values, const char *key) {
    for (int index = 0; index < values->count; ++index) {
        if (strcmp(values->keys[index], key) == 0) return index;
    }
    return -1;
}

StatusCode lex_predicate(const char *token, char *field, size_t field_size,
                         char *op, size_t op_size, char *value,
                         size_t value_size) {
    static const char *operators[] = {"==", "!=", "<=", ">=", "<", ">", "="};
    const char *best = NULL;
    const char *best_op = NULL;
    for (size_t index = 0; index < 7; ++index) {
        const char *position = strstr(token, operators[index]);
        if (position != NULL && position > token &&
            (best == NULL || position < best)) {
            best = position;
            best_op = operators[index];
        }
    }
    if (best == NULL) return ST_SYNTAX;
    size_t field_length = (size_t)(best - token);
    size_t op_length = strlen(best_op);
    size_t value_length = strlen(best + op_length);
    if (field_length >= field_size || op_length >= op_size ||
        value_length >= value_size || field_length == 0 || value_length == 0) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; index < field_length; ++index) {
        field[index] = (char)tolower((unsigned char)token[index]);
    }
    field[field_length] = '\0';
    strcpy(op, best_op);
    if (strcmp(op, "=") == 0) strcpy(op, "==");
    strcpy(value, best + op_length);
    return ST_OK;
}

bool lex_valid_id(const char *track_id) {
    size_t length = strlen(track_id);
    if (length == 0 || length > 16) return false;
    for (size_t index = 0; index < length; ++index) {
        char ch = track_id[index];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
              (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

void lex_upper(const char *source, char *out, size_t out_size) {
    size_t length = strlen(source);
    if (length >= out_size) length = out_size > 0 ? out_size - 1 : 0;
    for (size_t index = 0; index < length; ++index) {
        out[index] = (char)toupper((unsigned char)source[index]);
    }
    if (out_size > 0) out[length] = '\0';
}
