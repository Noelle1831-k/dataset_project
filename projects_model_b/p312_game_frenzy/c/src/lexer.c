#include "common.h"

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= MAX_TOKEN - 1) {
                return -1;
            }
            tokens[count][length] = *cursor;
            ++length;
            ++cursor;
        }
        tokens[count][length] = '\0';
        ++count;
    }
    return count;
}

bool lex_normalize_command(const char *token, char *output) {
    size_t length = strlen(token);
    if (length == 0) {
        return false;
    }
    size_t index = 0;
    for (; index < length; ++index) {
        if (!isalpha((unsigned char)token[index])) {
            return false;
        }
        output[index] = (char)toupper((unsigned char)token[index]);
    }
    output[length] = '\0';
    return true;
}

bool lex_valid_id(const char *value) {
    size_t length = strlen(value);
    if (length == 0 || length > MAX_ID) {
        return false;
    }
    if (!isalpha((unsigned char)value[0])) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        unsigned char character = (unsigned char)value[index];
        if (!isalnum(character) && character != '_' && character != '-') {
            return false;
        }
    }
    return true;
}

bool lex_parse_kv(char tokens[][MAX_TOKEN], int count, ArgList *args,
                  const char **error) {
    args->count = 0;
    for (int index = 0; index < count; ++index) {
        char *token = tokens[index];
        char *split = strchr(token, '=');
        if (split == NULL || split == token || split[1] == '\0'
            || strchr(split + 1, '=') != NULL) {
            *error = "BAD_SYNTAX";
            return false;
        }
        if (args->count >= MAX_ARGS) {
            *error = "BAD_ARG";
            return false;
        }
        size_t key_length = (size_t)(split - token);
        if (key_length == 0 || key_length >= MAX_KEY) {
            *error = "BAD_SYNTAX";
            return false;
        }
        Arg *slot = &args->items[args->count];
        for (size_t cursor = 0; cursor < key_length; ++cursor) {
            slot->key[cursor] = (char)tolower((unsigned char)token[cursor]);
        }
        slot->key[key_length] = '\0';
        snprintf(slot->value, MAX_VALUE, "%s", split + 1);
        for (int prior = 0; prior < args->count; ++prior) {
            if (strcmp(args->items[prior].key, slot->key) == 0) {
                *error = "DUP_ARG";
                return false;
            }
        }
        ++args->count;
    }
    return true;
}

bool lex_parse_i64(const char *text, int64_t low, int64_t high,
                   int64_t *value, const char **error) {
    if (text == NULL || text[0] == '\0') {
        *error = "BAD_ARG";
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        ++index;
    }
    if (text[index] == '\0') {
        *error = "BAD_ARG";
        return false;
    }
    uint64_t magnitude = 0;
    bool overflow = false;
    for (; text[index] != '\0'; ++index) {
        unsigned char character = (unsigned char)text[index];
        if (!isdigit(character)) {
            *error = "BAD_ARG";
            return false;
        }
        if (magnitude > 1000000000000000ULL) {
            overflow = true;
        } else {
            magnitude = magnitude * 10ULL
                + (uint64_t)(character - (unsigned char)'0');
        }
    }
    if (overflow) {
        *error = "OUT_OF_RANGE";
        return false;
    }
    int64_t parsed = (int64_t)magnitude;
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        *error = "OUT_OF_RANGE";
        return false;
    }
    *value = parsed;
    return true;
}

bool lex_has(const ArgList *args, const char *key) {
    for (int index = 0; index < args->count; ++index) {
        if (strcmp(args->items[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get(const ArgList *args, const char *key) {
    for (int index = 0; index < args->count; ++index) {
        if (strcmp(args->items[index].key, key) == 0) {
            return args->items[index].value;
        }
    }
    return NULL;
}

bool lex_check_keys(const ArgList *args, const char *const *required,
                    int required_count, const char *const *allowed,
                    int allowed_count, const char **error) {
    for (int index = 0; index < required_count; ++index) {
        if (!lex_has(args, required[index])) {
            *error = "MISSING_ARG";
            return false;
        }
    }
    for (int index = 0; index < args->count; ++index) {
        bool matched = false;
        for (int check = 0; check < allowed_count; ++check) {
            if (strcmp(args->items[index].key, allowed[check]) == 0) {
                matched = true;
                break;
            }
        }
        if (!matched) {
            *error = "BAD_ARG";
            return false;
        }
    }
    return true;
}

bool lex_only_keys(const ArgList *args, const char *const *allowed,
                   int allowed_count) {
    for (int index = 0; index < args->count; ++index) {
        bool matched = false;
        for (int check = 0; check < allowed_count; ++check) {
            if (strcmp(args->items[index].key, allowed[check]) == 0) {
                matched = true;
                break;
            }
        }
        if (!matched) {
            return false;
        }
    }
    return true;
}

void lex_upper_copy(const char *input, char *output, size_t capacity) {
    size_t index = 0;
    for (; input[index] != '\0' && index + 1 < capacity; ++index) {
        output[index] = (char)toupper((unsigned char)input[index]);
    }
    output[index] = '\0';
}

void lex_lower_copy(const char *input, char *output, size_t capacity) {
    size_t index = 0;
    for (; input[index] != '\0' && index + 1 < capacity; ++index) {
        output[index] = (char)tolower((unsigned char)input[index]);
    }
    output[index] = '\0';
}
