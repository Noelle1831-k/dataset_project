#include "common.h"

StatusCode lex_tokens(const char *line, char tokens[][LEX_TOKEN_CAP], int capacity, int *count) {
    int used = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
        size_t length = (size_t)(cursor - start);
        if (length >= LEX_TOKEN_CAP || used >= capacity) return ST_BAD_ARG;
        memcpy(tokens[used], start, length);
        tokens[used][length] = '\0';
        used++;
    }
    *count = used;
    return ST_OK;
}

int lex_arg_index(const Args *args, const char *key) {
    int i;
    for (i = 0; i < args->count; i++) {
        if (strcmp(args->items[i].key, key) == 0) return i;
    }
    return -1;
}

bool lex_has(const Args *args, const char *key) { return lex_arg_index(args, key) >= 0; }

const char *lex_get(const Args *args, const char *key, const char *fallback) {
    int index = lex_arg_index(args, key);
    return index < 0 ? fallback : args->items[index].value;
}

bool lex_only(const Args *args, const char *const *allowed, int allowed_count) {
    int i, j;
    for (i = 0; i < args->count; i++) {
        bool found = false;
        for (j = 0; j < allowed_count; j++) {
            if (strcmp(args->items[i].key, allowed[j]) == 0) { found = true; break; }
        }
        if (!found) return false;
    }
    return true;
}

bool lex_parse_args(char tokens[][LEX_TOKEN_CAP], int count, Args *args) {
    int i, j;
    memset(args, 0, sizeof(*args));
    if (count > LEX_ARGS_CAP - 1) return false;
    for (i = 0; i < count; i++) {
        char *equals = strchr(tokens[i], '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) return false;
        *equals = '\0';
        const char *key = tokens[i];
        const char *value = equals + 1;
        if (key[0] < 'a' || key[0] > 'z' || value[0] == '\0') return false;
        for (const char *p = key; *p != '\0'; p++) {
            if (!((*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9') || *p == '_'))
                return false;
        }
        for (j = 0; j < args->count; j++)
            if (strcmp(args->items[j].key, key) == 0) return false;
        snprintf(args->items[args->count].key, sizeof(args->items[0].key), "%s", key);
        snprintf(args->items[args->count].value, LEX_TOKEN_CAP, "%s", value);
        args->count++;
    }
    return true;
}

bool lex_is_int(const char *text) {
    const char *p = text;
    if (*p == '+' || *p == '-') p++;
    if (*p == '\0') return false;
    for (; *p != '\0'; p++) if (*p < '0' || *p > '9') return false;
    return true;
}

bool lex_to_i64(const char *text, int64_t *out) {
    char *end = NULL;
    long long value;
    if (!lex_is_int(text)) return false;
    errno = 0;
    value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') return false;
    *out = (int64_t)value;
    return true;
}

bool lex_bounded(const char *text, int64_t low, int64_t high, int64_t *out) {
    return lex_to_i64(text, out) && *out >= low && *out <= high;
}

bool lex_is_id(const char *text) {
    size_t length = strlen(text), i;
    if (length == 0 || length > 16) return false;
    if (!isalpha((unsigned char)text[0]) || (unsigned char)text[0] > 127) return false;
    for (i = 0; i < length; i++) {
        if ((unsigned char)text[i] > 127) return false;
        if (!isalnum((unsigned char)text[i])) return false;
    }
    return true;
}

StatusCode lex_csv(const char *text, char ids[][LEX_ID_CAP], int *count) {
    int used = 0, i;
    const char *start = text;
    while (true) {
        const char *comma = strchr(start, ',');
        size_t length = comma == NULL ? strlen(start) : (size_t)(comma - start);
        if (length == 0 || length >= LEX_ID_CAP || used >= MAX_CLIP_IDS) return ST_BAD_ARG;
        memcpy(ids[used], start, length);
        ids[used][length] = '\0';
        if (!lex_is_id(ids[used])) return ST_BAD_ARG;
        for (i = 0; i < used; i++) if (strcmp(ids[i], ids[used]) == 0) return ST_BAD_ARG;
        used++;
        if (comma == NULL) break;
        start = comma + 1;
    }
    *count = used;
    return used > 0 ? ST_OK : ST_BAD_ARG;
}
