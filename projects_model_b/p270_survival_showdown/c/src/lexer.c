#include "common.h"

static void copy_lower(char *dest, size_t cap, const char *src, size_t len) {
    for (size_t i = 0; i < len && i + 1 < cap; ++i) {
        dest[i] = (char)tolower((unsigned char)src[i]);
    }
    dest[len < cap ? len : cap - 1] = '\0';
}

void lex_tokenize(const char *line, Lexed *out) {
    char clean[2048];
    size_t n = 0;
    memset(out, 0, sizeof(*out));
    out->blank = true;
    for (size_t i = 0; line[i] != '\0' && line[i] != '#'; ++i) {
        if (n + 1 < sizeof(clean)) {
            clean[n++] = line[i];
        }
    }
    while (n > 0 && isspace((unsigned char)clean[n - 1])) {
        --n;
    }
    clean[n] = '\0';
    size_t begin = 0;
    while (begin < n && isspace((unsigned char)clean[begin])) {
        ++begin;
    }
    if (begin == n) {
        return;
    }
    out->blank = false;
    char *cursor = clean + begin;
    int part_index = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        size_t length = (size_t)(cursor - start);
        if (part_index == 0) {
            if (length + 1 >= LEX_COMMAND_MAX) {
                strcpy(out->error, "SYNTAX");
                return;
            }
            for (size_t i = 0; i < length; ++i) {
                out->command[i] = (char)toupper((unsigned char)start[i]);
            }
            out->command[length] = '\0';
        } else {
            const char *equal = memchr(start, '=', length);
            if (equal == NULL || equal == start || equal == start + length - 1) {
                strcpy(out->error, "SYNTAX");
                return;
            }
            size_t key_len = (size_t)(equal - start);
            size_t val_len = length - key_len - 1;
            if (key_len + 1 >= LEX_KEY_MAX || val_len + 1 >= LEX_VALUE_MAX) {
                strcpy(out->error, "SYNTAX");
                return;
            }
            if (out->token_count >= LEX_MAX_TOKENS - 1) {
                strcpy(out->error, "SYNTAX");
                return;
            }
            Token *token = &out->tokens[out->token_count];
            copy_lower(token->key, LEX_KEY_MAX, start, key_len);
            memcpy(token->value, equal + 1, val_len);
            token->value[val_len] = '\0';
            for (int i = 0; i < out->token_count; ++i) {
                if (strcmp(out->tokens[i].key, token->key) == 0) {
                    strcpy(out->error, "BAD_ARG");
                    return;
                }
            }
            out->token_count++;
        }
        ++part_index;
    }
}

const char *lex_get(const Lexed *lexed, const char *key) {
    for (int i = 0; i < lexed->token_count; ++i) {
        if (strcmp(lexed->tokens[i].key, key) == 0) {
            return lexed->tokens[i].value;
        }
    }
    return NULL;
}

const char *lex_keys(const Lexed *lexed, const char **required, int required_n,
                     const char **optional, int optional_n) {
    for (int i = 0; i < required_n; ++i) {
        if (lex_get(lexed, required[i]) == NULL) {
            return "BAD_ARG";
        }
    }
    for (int i = 0; i < lexed->token_count; ++i) {
        bool allowed = false;
        for (int j = 0; j < required_n; ++j) {
            if (strcmp(lexed->tokens[i].key, required[j]) == 0) {
                allowed = true;
            }
        }
        for (int j = 0; j < optional_n; ++j) {
            if (strcmp(lexed->tokens[i].key, optional[j]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return "BAD_ARG";
        }
    }
    return NULL;
}

bool lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    uint64_t value = 0;
    for (; text[index] != '\0'; ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        if (value > UINT64_C(1000000000000000000)) {
            return false;
        }
        value = value * UINT64_C(10) + (uint64_t)(text[index] - '0');
    }
    int64_t signed_value = negative ? -(int64_t)value : (int64_t)value;
    if (signed_value < low || signed_value > high) {
        return false;
    }
    *out = signed_value;
    return true;
}

bool lex_ident(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length < 1 || length > 12) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_') {
            return false;
        }
    }
    return true;
}

bool lex_choice(const char *text, const char *const *allowed, int allowed_n) {
    if (text == NULL) {
        return false;
    }
    for (int i = 0; i < allowed_n; ++i) {
        if (strcmp(text, allowed[i]) == 0) {
            return true;
        }
    }
    return false;
}
