#include "common.h"

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count == max_tokens) {
            return -1;
        }
        tokens[count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

void lex_command(char **tokens, int count, char *out, size_t out_size) {
    size_t i = 0;
    if (count <= 0 || out_size == 0) {
        if (out_size > 0) {
            out[0] = '\0';
        }
        return;
    }
    while (tokens[0][i] != '\0' && i + 1 < out_size) {
        out[i] = (char)toupper((unsigned char)tokens[0][i]);
        i++;
    }
    out[i] = '\0';
}

bool lex_valid_name(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > PA_MAX_NAME) {
        return false;
    }
    if (!isalpha((unsigned char)text[0])) {
        return false;
    }
    for (size_t i = 1; i < length; i++) {
        char ch = text[i];
        if (!isalnum((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(text);
    size_t start = 0;
    bool negative = false;
    int64_t value = 0;
    if (length == 0) {
        return false;
    }
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start == length || length - start > 10) {
        return false;
    }
    for (size_t i = start; i < length; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    for (size_t i = start; i < length; i++) {
        value = value * 10 + (text[i] - '0');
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

static bool key_allowed(const char *key, const char *const *allowed, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(key, allowed[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool lex_collect_args(char **tokens, int count, const char *const *allowed,
                      int allowed_count, ArgMap *out) {
    out->count = 0;
    for (int i = 1; i < count; i++) {
        char *token = tokens[i];
        char *split = strchr(token, '=');
        if (split == NULL || split == token || split[1] == '\0' ||
            strchr(split + 1, '=') != NULL) {
            return false;
        }
        *split = '\0';
        if (strlen(token) >= PA_MAX_TOKEN ||
            strlen(split + 1) >= PA_MAX_TOKEN ||
            out->count == PA_MAX_ARGS ||
            !key_allowed(token, allowed, allowed_count)) {
            return false;
        }
        for (int j = 0; j < out->count; j++) {
            if (strcmp(out->items[j].key, token) == 0) {
                return false;
            }
        }
        strcpy(out->items[out->count].key, token);
        strcpy(out->items[out->count].value, split + 1);
        out->count++;
    }
    return true;
}

const char *lex_find_arg(const ArgMap *args, const char *key) {
    for (int i = 0; i < args->count; i++) {
        if (strcmp(args->items[i].key, key) == 0) {
            return args->items[i].value;
        }
    }
    return NULL;
}

bool lex_require(const ArgMap *args, const char *const *keys, int key_count) {
    for (int i = 0; i < key_count; i++) {
        if (lex_find_arg(args, keys[i]) == NULL) {
            return false;
        }
    }
    return true;
}
