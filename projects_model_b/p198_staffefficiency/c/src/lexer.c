#include "common.h"

static const char *KNOWN[] = {
    "HIRE", "ASSIGN", "FEEDBACK", "TRAIN", "ROLLBACK", "FILTER", "REPORT"
};
static const char *EXITS[] = {"EXIT", "QUIT"};

void lex_init(TokenList *tokens) {
    tokens->items = NULL;
    tokens->count = 0;
    tokens->capacity = 0;
    tokens->overflow = false;
}

void lex_free(TokenList *tokens) {
    size_t index;
    for (index = 0; index < tokens->count; ++index) {
        free(tokens->items[index]);
    }
    free(tokens->items);
    lex_init(tokens);
}

static int lex_push(TokenList *tokens, const char *start, size_t length) {
    char *copy;
    char **grown;
    size_t capacity;
    if (tokens->count == tokens->capacity) {
        capacity = tokens->capacity == 0 ? 8 : tokens->capacity * 2;
        grown = (char **)realloc(tokens->items, capacity * sizeof(char *));
        if (grown == NULL) {
            return 0;
        }
        tokens->items = grown;
        tokens->capacity = capacity;
    }
    copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, start, length);
    copy[length] = '\0';
    tokens->items[tokens->count++] = copy;
    return 1;
}

int lex_split(const char *line, TokenList *tokens) {
    const char *cursor = line;
    while (*cursor != '\0') {
        const char *start;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (tokens->count == LEX_MAX_TOKENS) {
            tokens->overflow = true;
            return 1;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (!lex_push(tokens, start, (size_t)(cursor - start))) {
            return 0;
        }
    }
    return 1;
}

void lex_command(const TokenList *tokens, char output[32]) {
    size_t index = 0;
    if (tokens->count == 0) {
        output[0] = '\0';
        return;
    }
    while (index < 31 && tokens->items[0][index] != '\0') {
        output[index] = (char)toupper((unsigned char)tokens->items[0][index]);
        ++index;
    }
    output[index] = '\0';
}

bool lex_is_exit(const char *command) {
    size_t index;
    for (index = 0; index < sizeof(EXITS) / sizeof(EXITS[0]); ++index) {
        if (strcmp(command, EXITS[index]) == 0) {
            return true;
        }
    }
    return false;
}

bool lex_known_command(const char *command) {
    size_t index;
    for (index = 0; index < sizeof(KNOWN) / sizeof(KNOWN[0]); ++index) {
        if (strcmp(command, KNOWN[index]) == 0) {
            return true;
        }
    }
    return false;
}

bool lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *value) {
    const char *digits = token;
    bool negative = false;
    int64_t parsed = 0;
    size_t length;
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    if (digits[0] == '+' || digits[0] == '-') {
        negative = digits[0] == '-';
        ++digits;
    }
    length = strlen(digits);
    if (length == 0 || length > 9) {
        return false;
    }
    while (*digits != '\0') {
        if (!isdigit((unsigned char)*digits)) {
            return false;
        }
        parsed = parsed * 10 + (*digits - '0');
        ++digits;
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool lex_valid_id(const char *token) {
    size_t index;
    size_t length;
    if (token == NULL) {
        return false;
    }
    length = strlen(token);
    if (length < 1 || length > 16) {
        return false;
    }
    if (!(token[0] >= 'a' && token[0] <= 'z')) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        char letter = token[index];
        bool lower = letter >= 'a' && letter <= 'z';
        bool digit = letter >= '0' && letter <= '9';
        if (!lower && !digit && letter != '_') {
            return false;
        }
    }
    return true;
}

bool lex_parse_kv(const char *token, char *key, size_t key_size,
                  char *value, size_t value_size) {
    const char *equal;
    size_t key_length;
    size_t value_length;
    if (token == NULL) {
        return false;
    }
    equal = strchr(token, '=');
    if (equal == NULL || strchr(equal + 1, '=') != NULL) {
        return false;
    }
    key_length = (size_t)(equal - token);
    value_length = strlen(equal + 1);
    if (key_length == 0 || value_length == 0 ||
        key_length >= key_size || value_length >= value_size) {
        return false;
    }
    memcpy(key, token, key_length);
    key[key_length] = '\0';
    memcpy(value, equal + 1, value_length);
    value[value_length] = '\0';
    return true;
}
