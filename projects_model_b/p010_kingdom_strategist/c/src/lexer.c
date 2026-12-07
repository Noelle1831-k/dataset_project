#include "common.h"

void *lex_malloc(size_t size) {
    return malloc(size);
}

void *lex_calloc(size_t count, size_t size) {
    return calloc(count, size);
}

void *lex_realloc(void *memory, size_t size) {
    return realloc(memory, size);
}

char *lex_strdup(const char *text) {
    const size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, text, length + 1);
    return copy;
}

static bool lex_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\v' || ch == '\f' || ch == '\r';
}

static bool lex_push_arg(LexArgs *args, char *key, char *value) {
    if (args->count == args->capacity) {
        const size_t next = args->capacity == 0 ? 4 : args->capacity * 2;
        char **keys = (char **)lex_realloc(args->keys, next * sizeof(char *));
        char **values = (char **)lex_realloc(args->values, next * sizeof(char *));
        if (keys == NULL || values == NULL) {
            free(keys);
            free(values);
            return false;
        }
        args->keys = keys;
        args->values = values;
        args->capacity = next;
    }
    args->keys[args->count] = key;
    args->values[args->count] = value;
    args->count += 1;
    return true;
}

StatusCode lex_parse_line(const char *raw, LexLine *line) {
    memset(line, 0, sizeof(*line));
    const char *begin = raw;
    while (*begin != '\0' && lex_is_space(*begin)) {
        begin += 1;
    }
    const char *end = raw + strlen(raw);
    while (end > begin && lex_is_space(end[-1])) {
        end -= 1;
    }
    if (begin == end) {
        line->blank = true;
        return STATUS_OK;
    }
    line->storage = (char *)lex_malloc((size_t)(end - begin) + 1);
    if (line->storage == NULL) {
        return STATUS_SYNTAX;
    }
    memcpy(line->storage, begin, (size_t)(end - begin));
    line->storage[end - begin] = '\0';
    char *cursor = line->storage;
    while (*cursor != '\0') {
        while (*cursor != '\0' && lex_is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        char *token = cursor;
        while (*cursor != '\0' && !lex_is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
        if (line->command == NULL) {
            line->command = token;
            continue;
        }
        char *equal = strchr(token, '=');
        if (equal == NULL || strchr(equal + 1, '=') != NULL) {
            return STATUS_SYNTAX;
        }
        *equal = '\0';
        char *key = token;
        char *value = equal + 1;
        if (*key == '\0' || *value == '\0' || lex_has_arg(&line->args, key)) {
            return STATUS_SYNTAX;
        }
        if (!lex_push_arg(&line->args, key, value)) {
            return STATUS_SYNTAX;
        }
    }
    if (line->command == NULL) {
        line->blank = true;
        return STATUS_OK;
    }
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        if (line->args.count != 0) {
            return STATUS_SYNTAX;
        }
        line->stop = true;
    }
    return STATUS_OK;
}

void lex_line_destroy(LexLine *line) {
    free(line->args.keys);
    free(line->args.values);
    free(line->storage);
    memset(line, 0, sizeof(*line));
}

bool lex_has_arg(const LexArgs *args, const char *key) {
    for (size_t index = 0; index < args->count; ++index) {
        if (strcmp(args->keys[index], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_arg(const LexArgs *args, const char *key) {
    for (size_t index = 0; index < args->count; ++index) {
        if (strcmp(args->keys[index], key) == 0) {
            return args->values[index];
        }
    }
    return NULL;
}

StatusCode lex_require(const LexArgs *args, const char *const *keys, size_t count) {
    for (size_t index = 0; index < count; ++index) {
        if (!lex_has_arg(args, keys[index])) {
            return STATUS_SYNTAX;
        }
    }
    return STATUS_OK;
}

bool lex_decode_int(const char *raw, int64_t *value_out) {
    if (raw == NULL || *raw == '\0') {
        return false;
    }
    size_t first = (raw[0] == '+' || raw[0] == '-') ? 1 : 0;
    const size_t digits = strlen(raw) - first;
    if (digits == 0 || digits > 10) {
        return false;
    }
    int64_t magnitude = 0;
    for (size_t index = first; index < strlen(raw); ++index) {
        if (raw[index] < '0' || raw[index] > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (int64_t)(raw[index] - '0');
    }
    const int64_t value = raw[0] == '-' ? -magnitude : magnitude;
    if (value < INT64_C(-2000000000) || value > INT64_C(2000000000)) {
        return false;
    }
    *value_out = value;
    return true;
}

StatusCode lex_positive(const LexArgs *args, const char *key, int64_t maximum,
                        int64_t *value_out) {
    const char *raw = lex_arg(args, key);
    int64_t value = 0;
    if (raw == NULL || !lex_decode_int(raw, &value) || value <= 0 || value > maximum) {
        return STATUS_SYNTAX;
    }
    *value_out = value;
    return STATUS_OK;
}

StatusCode lex_nonnegative(const LexArgs *args, const char *key, int64_t maximum,
                           int64_t *value_out) {
    const char *raw = lex_arg(args, key);
    int64_t value = 0;
    if (raw == NULL || !lex_decode_int(raw, &value) || value < 0 || value > maximum) {
        return STATUS_SYNTAX;
    }
    *value_out = value;
    return STATUS_OK;
}
