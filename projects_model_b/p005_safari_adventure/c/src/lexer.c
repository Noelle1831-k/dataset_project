#include "common.h"

void ll_init(LineList *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

int ll_add(LineList *list, const char *text) {
    if (list->count == list->capacity) {
        int next = list->capacity == 0 ? 4 : list->capacity * 2;
        char **grown = (char **)realloc(list->items, (size_t)next * sizeof(char *));
        if (grown == NULL) return 0;
        list->items = grown;
        list->capacity = next;
    }
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) return 0;
    memcpy(copy, text, length + 1);
    list->items[list->count++] = copy;
    return 1;
}

void ll_free(LineList *list) {
    if (list->items != NULL) {
        for (int index = 0; index < list->count; ++index) free(list->items[index]);
        free(list->items);
    }
    ll_init(list);
}

static bool ascii_word(const char *word) {
    for (const char *scan = word; *scan != '\0'; ++scan) {
        if ((unsigned char)*scan > 127) return false;
    }
    return true;
}

static void upper_copy(const char *source, char *target, size_t capacity) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < capacity) {
        target[index] = (char)toupper((unsigned char)source[index]);
        ++index;
    }
    target[index] = '\0';
}

static void upper_span(const char *source, size_t length, char *target, size_t capacity) {
    size_t index = 0;
    while (index < length && index + 1 < capacity) {
        target[index] = (char)toupper((unsigned char)source[index]);
        ++index;
    }
    target[index] = '\0';
}

static int find_arg(const LexLine *line, const char *key) {
    for (int index = 0; index < line->arg_count; ++index) {
        if (strcmp(line->args[index].key, key) == 0) return index;
    }
    return -1;
}

static int lex_syntax(const char **error) {
    *error = "SYNTAX";
    return -1;
}

int lex_parse(const char *raw, LexLine *line, const char **error) {
    memset(line, 0, sizeof(*line));
    const char *scan = raw;
    while (*scan != '\0' && isspace((unsigned char)*scan)) ++scan;
    if (*scan == '\0') return 0;
    const char *word = scan;
    while (*scan != '\0' && !isspace((unsigned char)*scan)) ++scan;
    size_t length = (size_t)(scan - word);
    if (length == 0 || length >= sizeof(line->command)) return lex_syntax(error);
    upper_span(word, length, line->command, sizeof(line->command));
    while (*scan != '\0') {
        while (*scan != '\0' && isspace((unsigned char)*scan)) ++scan;
        if (*scan == '\0') break;
        word = scan;
        while (*scan != '\0' && !isspace((unsigned char)*scan)) ++scan;
        length = (size_t)(scan - word);
        if (length == 0 || length >= sizeof(line->args[0].value)) {
            return lex_syntax(error);
        }
        const char *equals = memchr(word, '=', length);
        if (equals != NULL) {
            size_t key_length = (size_t)(equals - word);
            size_t value_length = length - key_length - 1;
            if (key_length == 0 || key_length >= sizeof(line->args[0].key) ||
                value_length == 0) {
                return lex_syntax(error);
            }
            char key[24];
            char value[80];
            for (size_t index = 0; index < key_length; ++index) {
                key[index] = (char)tolower((unsigned char)word[index]);
            }
            key[key_length] = '\0';
            memcpy(value, equals + 1, value_length);
            value[value_length] = '\0';
            if (!ascii_word(key)) return lex_syntax(error);
            if (find_arg(line, key) >= 0) return lex_syntax(error);
            if (line->arg_count >= 16) return lex_syntax(error);
            strcpy(line->args[line->arg_count].key, key);
            strcpy(line->args[line->arg_count].value, value);
            ++line->arg_count;
        } else {
            if (line->positional_count >= 8) return lex_syntax(error);
            upper_span(word, length, line->positionals[line->positional_count],
                       sizeof(line->positionals[0]));
            ++line->positional_count;
        }
    }
    return 1;
}

bool lex_has_arg(const LexLine *line, const char *key) {
    return find_arg(line, key) >= 0;
}

const char *lex_check_keys(const LexLine *line, const char *const *allowed, int count) {
    for (int arg = 0; arg < line->arg_count; ++arg) {
        bool known = false;
        for (int index = 0; index < count; ++index) {
            if (strcmp(line->args[arg].key, allowed[index]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) return "BAD_ARG";
    }
    return NULL;
}

const char *lex_token_arg(const LexLine *line, const char *key, bool required,
                          const char *fallback, char *out, size_t capacity) {
    int found = find_arg(line, key);
    if (found < 0) {
        if (required) return "BAD_ARG";
        snprintf(out, capacity, "%s", fallback);
        return NULL;
    }
    upper_copy(line->args[found].value, out, capacity);
    return NULL;
}

const char *lex_int_arg(const LexLine *line, const char *key, bool required,
                        int64_t fallback, int64_t low, int64_t high, int64_t *out) {
    int found = find_arg(line, key);
    if (found < 0) {
        if (required) return "BAD_ARG";
        *out = fallback;
        return NULL;
    }
    const char *raw = line->args[found].value;
    if (*raw == '\0') return "BAD_ARG";
    int64_t value = 0;
    for (const char *scan = raw; *scan != '\0'; ++scan) {
        if (*scan < '0' || *scan > '9') return "BAD_ARG";
        int digit = *scan - '0';
        if (value > (INT64_MAX - digit) / 10) return "BAD_ARG";
        value = value * 10 + digit;
    }
    if (value < low || value > high) return "BAD_ARG";
    *out = value;
    return NULL;
}
