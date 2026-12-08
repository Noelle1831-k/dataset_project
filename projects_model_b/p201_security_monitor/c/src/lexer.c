#include "common.h"

static void lex_lower(char *text) {
    for (; *text != '\0'; text++) {
        *text = (char)tolower((unsigned char)*text);
    }
}

const char *lex_split(const char *line, char tokens[][LEX_TOKEN_MAX], int *count) {
    const char *cursor = line;
    int total = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= LEX_TOKEN_MAX - 1) {
                return "SYNTAX";
            }
            tokens[total][length++] = *cursor++;
        }
        tokens[total][length] = '\0';
        total++;
        if (total >= LEX_MAX_TOKENS) {
            return "SYNTAX";
        }
    }
    *count = total;
    return NULL;
}

const char *lex_pairs(char tokens[][LEX_TOKEN_MAX], int count, LexPairs *pairs) {
    pairs->count = 0;
    for (int index = 0; index < count; index++) {
        const char *token = tokens[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' || strchr(equals + 1, '=') != NULL) {
            return "SYNTAX";
        }
        int key_length = (int)(equals - token);
        if (key_length <= 0 || key_length >= 32 || strlen(equals + 1) >= LEX_TOKEN_MAX) {
            return "SYNTAX";
        }
        if (pairs->count >= LEX_MAX_PAIRS) {
            return "BAD_ARG";
        }
        LexPair *pair = &pairs->items[pairs->count];
        memcpy(pair->key, token, (size_t)key_length);
        pair->key[key_length] = '\0';
        lex_lower(pair->key);
        strcpy(pair->value, equals + 1);
        for (int other = 0; other < pairs->count; other++) {
            if (strcmp(pairs->items[other].key, pair->key) == 0) {
                return "BAD_ARG";
            }
        }
        pairs->count++;
    }
    return NULL;
}

static int lex_member(const char *key, const char *const *list, int count) {
    for (int index = 0; index < count; index++) {
        if (strcmp(key, list[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

const char *lex_require(const LexPairs *pairs, const char *const *required, int nreq,
                        const char *const *optional, int nopt) {
    for (int index = 0; index < pairs->count; index++) {
        const char *key = pairs->items[index].key;
        if (!lex_member(key, required, nreq) && !lex_member(key, optional, nopt)) {
            return "BAD_ARG";
        }
    }
    for (int index = 0; index < nreq; index++) {
        if (lex_get(pairs, required[index]) == NULL) {
            return "SYNTAX";
        }
    }
    return NULL;
}

const char *lex_get(const LexPairs *pairs, const char *key) {
    for (int index = 0; index < pairs->count; index++) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return pairs->items[index].value;
        }
    }
    return NULL;
}

const char *lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return "BAD_ARG";
    }
    int64_t value = 0;
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        if (*cursor < '0' || *cursor > '9') {
            return "BAD_ARG";
        }
        int digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return "BAD_ARG";
        }
        value = value * 10 + digit;
    }
    if (value < low || value > high) {
        return "BAD_ARG";
    }
    *out = value;
    return NULL;
}

const char *lex_validate_id(const char *text, char out[ID_TEXT_MAX]) {
    if (text == NULL) {
        return "BAD_ARG";
    }
    size_t length = strlen(text);
    if (length == 0 || length >= ID_TEXT_MAX) {
        return "BAD_ARG";
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return "BAD_ARG";
        }
    }
    strcpy(out, text);
    return NULL;
}

const char *lex_validate_ip(const char *text, char out[IP_TEXT_MAX]) {
    if (text == NULL || *text == '\0' || strlen(text) >= IP_TEXT_MAX) {
        return "BAD_ARG";
    }
    const char *cursor = text;
    int parts = 0;
    while (true) {
        const char *start = cursor;
        int value = 0;
        while (*cursor >= '0' && *cursor <= '9') {
            value = value * 10 + (*cursor - '0');
            cursor++;
        }
        int length = (int)(cursor - start);
        if (length == 0 || length > 3 || value > 255) {
            return "BAD_ARG";
        }
        parts++;
        if (*cursor == '.') {
            cursor++;
            if (parts >= 4) {
                return "BAD_ARG";
            }
            continue;
        }
        break;
    }
    if (*cursor != '\0' || parts != 4) {
        return "BAD_ARG";
    }
    strcpy(out, text);
    return NULL;
}

const char *lex_validate_proto(const char *text, char out[PROTO_TEXT_MAX]) {
    if (text == NULL || strlen(text) >= PROTO_TEXT_MAX) {
        return "BAD_ARG";
    }
    strcpy(out, text);
    lex_lower(out);
    if (strcmp(out, "icmp") != 0 && strcmp(out, "tcp") != 0 && strcmp(out, "udp") != 0) {
        return "BAD_ARG";
    }
    return NULL;
}
