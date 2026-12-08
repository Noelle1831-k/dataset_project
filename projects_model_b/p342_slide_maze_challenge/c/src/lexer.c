#include "common.h"

static void trim_copy(const char *raw, char *out, size_t cap)
{
    size_t begin = 0;
    size_t len;
    while (raw[begin] != '\0' && isspace((unsigned char)raw[begin])) {
        begin += 1;
    }
    len = strlen(raw + begin);
    while (len > 0 && isspace((unsigned char)raw[begin + len - 1])) {
        len -= 1;
    }
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(out, raw + begin, len);
    out[len] = '\0';
}

StatusCode lex_tokenize(const char *raw, char *command, size_t cap,
                        Option *options, int *count)
{
    char text[512];
    char piece[256];
    size_t pos = 0;
    int used = 0;
    trim_copy(raw, text, sizeof(text));
    *count = 0;
    if (text[0] == '\0') {
        command[0] = '\0';
        return ST_OK;
    }
    while (text[pos] != '\0' && !isspace((unsigned char)text[pos])) {
        pos += 1;
    }
    if (pos >= cap) {
        pos = cap - 1;
    }
    memcpy(command, text, pos);
    command[pos] = '\0';
    for (size_t i = 0; i < pos; i += 1) {
        command[i] = (char)toupper((unsigned char)command[i]);
    }
    while (text[pos] != '\0') {
        char *eq;
        size_t key_len;
        size_t value_len;
        while (text[pos] != '\0' && isspace((unsigned char)text[pos])) {
            pos += 1;
        }
        if (text[pos] == '\0') {
            break;
        }
        size_t start = pos;
        while (text[pos] != '\0' && !isspace((unsigned char)text[pos])) {
            pos += 1;
        }
        if (pos - start >= sizeof(piece)) {
            return ST_SYNTAX;
        }
        memcpy(piece, text + start, pos - start);
        piece[pos - start] = '\0';
        eq = strchr(piece, '=');
        if (eq == NULL) {
            return ST_SYNTAX;
        }
        key_len = (size_t)(eq - piece);
        value_len = strlen(eq + 1);
        if (key_len == 0 || value_len == 0 || key_len >= LEX_KEY_CAP ||
            value_len >= LEX_VALUE_CAP || used >= LEX_MAX_OPTS) {
            return ST_SYNTAX;
        }
        memcpy(options[used].key, piece, key_len);
        options[used].key[key_len] = '\0';
        memcpy(options[used].value, eq + 1, value_len + 1);
        for (int i = 0; i < used; i += 1) {
            if (strcmp(options[i].key, options[used].key) == 0) {
                return ST_SYNTAX;
            }
        }
        used += 1;
    }
    *count = used;
    return ST_OK;
}

StatusCode lex_require_keys(const Option *options, int count,
                            const char *const *required, int nrequired,
                            const char *const *allowed, int nallowed)
{
    for (int i = 0; i < count; i += 1) {
        bool known = false;
        for (int j = 0; j < nallowed; j += 1) {
            if (strcmp(options[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_SYNTAX;
        }
    }
    for (int i = 0; i < nrequired; i += 1) {
        if (lex_get(options, count, required[i]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

const char *lex_get(const Option *options, int count, const char *key)
{
    for (int i = 0; i < count; i += 1) {
        if (strcmp(options[i].key, key) == 0) {
            return options[i].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_uint(const char *text, int64_t low, int64_t high, int64_t *out)
{
    int64_t value = 0;
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return ST_BAD_ARG;
        }
        value = value * 10 + (text[i] - '0');
        if (value > high) {
            return ST_BAD_ARG;
        }
    }
    if (value < low) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_coord(const char *text, Coord *out)
{
    const char *colon = strchr(text, ':');
    char left[32];
    char right[32];
    size_t len;
    int64_t x = 0;
    int64_t y = 0;
    if (colon == NULL || strchr(colon + 1, ':') != NULL) {
        return ST_BAD_ARG;
    }
    len = (size_t)(colon - text);
    if (len == 0 || len >= sizeof(left)) {
        return ST_BAD_ARG;
    }
    memcpy(left, text, len);
    left[len] = '\0';
    if (strlen(colon + 1) >= sizeof(right)) {
        return ST_BAD_ARG;
    }
    strcpy(right, colon + 1);
    if (lex_parse_uint(left, 0, 11, &x) != ST_OK ||
        lex_parse_uint(right, 0, 11, &y) != ST_OK) {
        return ST_BAD_ARG;
    }
    out->x = (int)x;
    out->y = (int)y;
    return ST_OK;
}

StatusCode lex_parse_coord_list(const char *text, Coord *out, int max, int *count)
{
    const char *cursor = text;
    int used = 0;
    if (text == NULL || text[0] == '\0') {
        *count = 0;
        return ST_OK;
    }
    while (true) {
        const char *comma = strchr(cursor, ',');
        size_t len = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        char atom[64];
        if (len == 0 || len >= sizeof(atom) || used >= max) {
            return ST_BAD_ARG;
        }
        memcpy(atom, cursor, len);
        atom[len] = '\0';
        if (lex_parse_coord(atom, &out[used]) != ST_OK) {
            return ST_BAD_ARG;
        }
        used += 1;
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    *count = used;
    return ST_OK;
}
