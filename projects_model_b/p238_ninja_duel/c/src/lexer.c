#include "common.h"

void out_reset(OutLines *out) {
    out->count = 0;
}

char *out_next(OutLines *out) {
    if (out->count >= OUT_MAX) {
        return NULL;
    }
    return out->line[out->count];
}

void out_add(OutLines *out, const char *text) {
    char *slot = out_next(out);
    if (slot == NULL) {
        return;
    }
    snprintf(slot, OUT_LEN, "%s", text);
    out->count += 1;
}

const char *lex_split(const char *line, TokenList *tokens) {
    size_t length = strlen(line);
    size_t index = 0;
    if (length > MAX_LINE) {
        return "SYNTAX";
    }
    tokens->count = 0;
    while (index < length) {
        while (index < length && isspace((unsigned char)line[index])) {
            index += 1;
        }
        size_t start = index;
        while (index < length && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index > start) {
            size_t size = index - start;
            if (tokens->count >= TOKEN_MAX || size >= TOKEN_LEN) {
                return "SYNTAX";
            }
            memcpy(tokens->item[tokens->count], line + start, size);
            tokens->item[tokens->count][size] = '\0';
            tokens->count += 1;
        }
    }
    return NULL;
}

const char *lex_parse_pairs(const TokenList *tokens, Pairs *pairs) {
    pairs->count = 0;
    for (int i = 0; i < tokens->count; ++i) {
        const char *token = tokens->item[i];
        const char *eq = strchr(token, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL || eq == token || eq[1] == '\0') {
            return "SYNTAX";
        }
        size_t key_length = (size_t)(eq - token);
        size_t value_length = strlen(eq + 1);
        if (key_length >= KEY_LEN || value_length >= VALUE_LEN || pairs->count >= PAIR_MAX) {
            return "SYNTAX";
        }
        for (int j = 0; j < pairs->count; ++j) {
            if (strlen(pairs->items[j].key) == key_length &&
                strncmp(pairs->items[j].key, token, key_length) == 0) {
                return "SYNTAX";
            }
        }
        snprintf(pairs->items[pairs->count].key, KEY_LEN, "%.*s", (int)key_length, token);
        snprintf(pairs->items[pairs->count].value, VALUE_LEN, "%s", eq + 1);
        pairs->count += 1;
    }
    return NULL;
}

const char *lex_require(const Pairs *pairs, const char *const *allowed, int allowed_count,
                        const char *const *required, int required_count) {
    for (int i = 0; i < pairs->count; ++i) {
        bool found = false;
        for (int j = 0; j < allowed_count; ++j) {
            if (strcmp(pairs->items[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return "ARG";
        }
    }
    for (int i = 0; i < required_count; ++i) {
        bool found = false;
        for (int j = 0; j < pairs->count; ++j) {
            if (strcmp(pairs->items[j].key, required[i]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return "ARG";
        }
    }
    return NULL;
}

const char *lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return "ARG";
    }
    size_t index = 0;
    bool negative = text[0] == '-';
    if (negative) {
        index = 1;
    }
    if (text[index] == '\0') {
        return "ARG";
    }
    int64_t value = 0;
    for (; text[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)text[index])) {
            return "ARG";
        }
        int digit = text[index] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return "ARG";
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return "ARG";
    }
    *out = value;
    return NULL;
}

const char *lex_id(const char *text, char *out) {
    size_t length = strlen(text);
    if (length == 0 || length >= ID_LEN) {
        return "ARG";
    }
    for (size_t i = 0; i < length; ++i) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_' && text[i] != '-') {
            return "ARG";
        }
    }
    memcpy(out, text, length + 1);
    return NULL;
}

const char *lex_value(const Pairs *pairs, const char *key) {
    for (int i = 0; i < pairs->count; ++i) {
        if (strcmp(pairs->items[i].key, key) == 0) {
            return pairs->items[i].value;
        }
    }
    return NULL;
}
