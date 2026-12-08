#include "common.h"

bool fault_set(Fault *fault, const char *code) {
    snprintf(fault->code, sizeof(fault->code), "%s", code);
    return false;
}

int lex_split(const char *line, char *command, TokenList *tokens, Fault *fault) {
    size_t index = 0;
    size_t length = strlen(line);
    tokens->count = 0;
    while (index < length) {
        while (index < length && isspace((unsigned char)line[index]) != 0) {
            index += 1;
        }
        size_t start = index;
        while (index < length && isspace((unsigned char)line[index]) == 0) {
            index += 1;
        }
        if (index > start) {
            size_t span = index - start;
            if (tokens->count >= MAX_TOKENS + 1) {
                fault_set(fault, "ERR BAD_TOKEN");
                return -1;
            }
            if (span >= sizeof(tokens->text[0])) {
                fault_set(fault, "ERR BAD_TOKEN");
                return -1;
            }
            memcpy(tokens->text[tokens->count], line + start, span);
            tokens->text[tokens->count][span] = '\0';
            tokens->count += 1;
        }
    }
    if (tokens->count == 0) {
        return 0;
    }
    size_t command_length = strlen(tokens->text[0]);
    for (size_t pos = 0; pos <= command_length; pos += 1) {
        command[pos] = (char)toupper((unsigned char)tokens->text[0][pos]);
    }
    for (int slot = 1; slot < tokens->count; slot += 1) {
        memcpy(tokens->text[slot - 1], tokens->text[slot], strlen(tokens->text[slot]) + 1);
    }
    tokens->count -= 1;
    return 1;
}

bool lex_pairs(const TokenList *tokens, PairList *pairs, Fault *fault) {
    pairs->count = 0;
    for (int slot = 0; slot < tokens->count; slot += 1) {
        const char *token = tokens->text[slot];
        const char *equals = strchr(token, '=');
        if (equals == NULL) {
            return fault_set(fault, "ERR BAD_TOKEN");
        }
        size_t key_length = (size_t)(equals - token);
        size_t raw_length = strlen(equals + 1);
        if (key_length == 0 || key_length > MAX_KEY) {
            return fault_set(fault, "ERR BAD_TOKEN");
        }
        if (raw_length == 0 || raw_length > MAX_RAW) {
            return fault_set(fault, "ERR BAD_VALUE");
        }
        char keybuf[MAX_KEY + 1];
        memcpy(keybuf, token, key_length);
        keybuf[key_length] = '\0';
        for (int slot2 = 0; slot2 < pairs->count; slot2 += 1) {
            if (strcmp(pairs->key[slot2], keybuf) == 0) {
                return fault_set(fault, "ERR DUP_KEY");
            }
        }
        memcpy(pairs->key[pairs->count], keybuf, key_length + 1);
        memcpy(pairs->value[pairs->count], equals + 1, raw_length + 1);
        pairs->count += 1;
    }
    return true;
}

const char *lex_find(const PairList *pairs, const char *key) {
    for (int slot = 0; slot < pairs->count; slot += 1) {
        if (strcmp(pairs->key[slot], key) == 0) {
            return pairs->value[slot];
        }
    }
    return NULL;
}

bool lex_int(const PairList *pairs, const char *key, int64_t low, int64_t high,
             int64_t *out, Fault *fault) {
    const char *raw = lex_find(pairs, key);
    if (raw == NULL) {
        return fault_set(fault, "ERR MISSING_ARG");
    }
    size_t pos = 0;
    bool negative = false;
    int64_t value = 0;
    if (raw[0] == '-') {
        negative = true;
        pos = 1;
    }
    if (raw[pos] == '\0') {
        return fault_set(fault, "ERR BAD_TYPE");
    }
    for (; raw[pos] != '\0'; pos += 1) {
        if (isdigit((unsigned char)raw[pos]) == 0) {
            return fault_set(fault, "ERR BAD_TYPE");
        }
        if (value > 1000000000000LL) {
            return fault_set(fault, "ERR RANGE");
        }
        value = value * 10 + (raw[pos] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return fault_set(fault, "ERR RANGE");
    }
    *out = value;
    return true;
}

bool lex_optional(const PairList *pairs, const char *key, int64_t fallback,
                  int64_t low, int64_t high, int64_t *out, Fault *fault) {
    if (lex_find(pairs, key) == NULL) {
        *out = fallback;
        return true;
    }
    return lex_int(pairs, key, low, high, out, fault);
}

bool lex_word(const PairList *pairs, const char *key, const NameList *allowed,
              const char *unknown_code, char *out, Fault *fault) {
    const char *raw = lex_find(pairs, key);
    if (raw == NULL) {
        return fault_set(fault, "ERR MISSING_ARG");
    }
    size_t length = strlen(raw);
    if (length == 0 || length >= MAX_NAME) {
        return fault_set(fault, "ERR BAD_TYPE");
    }
    for (size_t pos = 0; pos < length; pos += 1) {
        if (isalpha((unsigned char)raw[pos]) == 0) {
            return fault_set(fault, "ERR BAD_TYPE");
        }
        out[pos] = (char)tolower((unsigned char)raw[pos]);
    }
    out[length] = '\0';
    for (int slot = 0; slot < allowed->count; slot += 1) {
        if (strcmp(allowed->names[slot], out) == 0) {
            return true;
        }
    }
    return fault_set(fault, unknown_code);
}
