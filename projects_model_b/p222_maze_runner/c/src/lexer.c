#include "common.h"

#define COMMAND_COUNT 8

static const char *const COMMANDS[COMMAND_COUNT] = {
    "INIT", "MOVE", "COLLECT", "UNDO", "STATE", "QUERY", "SCORE", "STATS"
};

static bool equals_ci(const char *left, const char *right) {
    size_t i = 0;
    while (left[i] != '\0' && right[i] != '\0') {
        if (tolower((unsigned char)left[i]) !=
            tolower((unsigned char)right[i])) {
            return false;
        }
        i += 1;
    }
    return left[i] == '\0' && right[i] == '\0';
}

bool lex_is_blank(const char *line) {
    size_t i = 0;
    while (line[i] != '\0') {
        if (!isspace((unsigned char)line[i])) {
            return false;
        }
        i += 1;
    }
    return true;
}

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

const char *lex_split_command(char **tokens, int count, char **args,
                              int *arg_count) {
    int i;
    if (count <= 0) {
        *arg_count = 0;
        return NULL;
    }
    for (i = 0; tokens[0][i] != '\0'; i += 1) {
        tokens[0][i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    *arg_count = count - 1;
    for (i = 1; i < count; i += 1) {
        args[i - 1] = tokens[i];
    }
    return tokens[0];
}

bool lex_parse_keyvals(char **args, int arg_count, KeyValues *kv) {
    int i;
    kv->count = 0;
    if (arg_count > MAX_PAIRS) {
        return false;
    }
    for (i = 0; i < arg_count; i += 1) {
        char *at = strchr(args[i], '=');
        size_t key_len;
        size_t value_len;
        int j;
        if (at == NULL || at == args[i] || at[1] == '\0') {
            return false;
        }
        key_len = (size_t)(at - args[i]);
        value_len = strlen(at + 1);
        if (key_len >= KEY_LENGTH || value_len >= VALUE_LENGTH) {
            return false;
        }
        for (j = 0; j < kv->count; j += 1) {
            if (strlen(kv->items[j].key) == key_len &&
                strncmp(kv->items[j].key, args[i], key_len) == 0) {
                return false;
            }
        }
        memcpy(kv->items[kv->count].key, args[i], key_len);
        kv->items[kv->count].key[key_len] = '\0';
        memcpy(kv->items[kv->count].value, at + 1, value_len);
        kv->items[kv->count].value[value_len] = '\0';
        kv->count += 1;
    }
    return true;
}

bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    size_t i = 0;
    bool negative = false;
    int64_t value = 0;
    if (raw == NULL) {
        return false;
    }
    if (raw[i] == '+' || raw[i] == '-') {
        negative = raw[i] == '-';
        i += 1;
    }
    if (raw[i] == '\0') {
        return false;
    }
    for (; raw[i] != '\0'; i += 1) {
        int64_t digit;
        if (raw[i] < '0' || raw[i] > '9') {
            return false;
        }
        digit = (int64_t)(raw[i] - '0');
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

bool lex_parse_choice(const char *raw, const char *const *allowed, int count,
                      const char **out) {
    int i;
    if (raw == NULL) {
        return false;
    }
    for (i = 0; i < count; i += 1) {
        if (equals_ci(raw, allowed[i])) {
            *out = allowed[i];
            return true;
        }
    }
    return false;
}

bool lex_has_key(const KeyValues *kv, const char *key) {
    int i;
    for (i = 0; i < kv->count; i += 1) {
        if (strcmp(kv->items[i].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get(const KeyValues *kv, const char *key) {
    int i;
    for (i = 0; i < kv->count; i += 1) {
        if (strcmp(kv->items[i].key, key) == 0) {
            return kv->items[i].value;
        }
    }
    return NULL;
}

bool lex_reject_unknown(const KeyValues *kv, const char *const *allowed,
                        int count) {
    int i;
    int j;
    for (i = 0; i < kv->count; i += 1) {
        bool found = false;
        for (j = 0; j < count; j += 1) {
            if (strcmp(kv->items[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return true;
        }
    }
    return false;
}

bool lex_is_exit_word(const char *word) {
    return strcmp(word, "EXIT") == 0 || strcmp(word, "QUIT") == 0;
}

bool lex_is_command(const char *word) {
    int i;
    for (i = 0; i < COMMAND_COUNT; i += 1) {
        if (strcmp(word, COMMANDS[i]) == 0) {
            return true;
        }
    }
    return false;
}

void lex_emit_error(const char *code) {
    printf("ERR %s\n", code);
}
