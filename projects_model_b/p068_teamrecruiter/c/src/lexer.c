#include "common.h"

bool lex_identifier_ok(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 32) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (!isalnum(ch) && ch != '_' && ch != '.' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t *value) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0') {
        return false;
    }
    *value = (int64_t)parsed;
    return true;
}

const char *lex_pairs_get(const Pairs *pairs, const char *key) {
    for (int i = 0; i < pairs->count; i++) {
        if (strcmp(pairs->items[i].key, key) == 0) {
            return pairs->items[i].value;
        }
    }
    return NULL;
}

IntOut lex_decode_int(const Pairs *pairs, const char *key, int64_t low, int64_t high) {
    IntOut result = {false, 0, "ERR MISSING_ARG"};
    const char *raw = lex_pairs_get(pairs, key);
    if (raw == NULL) {
        return result;
    }
    int64_t value = 0;
    if (!lex_parse_int(raw, &value)) {
        result.error = "ERR TYPE";
        return result;
    }
    if (value < low || value > high) {
        result.error = "ERR RANGE";
        return result;
    }
    result.ok = true;
    result.value = value;
    result.error = NULL;
    return result;
}

IntOut lex_decode_optional(const Pairs *pairs, const char *key, int64_t low,
                           int64_t high, int64_t fallback) {
    if (lex_pairs_get(pairs, key) == NULL) {
        IntOut result = {true, fallback, NULL};
        return result;
    }
    return lex_decode_int(pairs, key, low, high);
}

const char *lex_reject_unknown(const Pairs *pairs, const char *const *allowed, int n) {
    for (int i = 0; i < pairs->count; i++) {
        bool known = false;
        for (int j = 0; j < n; j++) {
            if (strcmp(pairs->items[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return "ERR UNKNOWN_ARG";
        }
    }
    return NULL;
}

const char *lex_has_only(const Pairs *pairs, const char *const *keys, int n) {
    for (int i = 0; i < n; i++) {
        if (lex_pairs_get(pairs, keys[i]) == NULL) {
            return "ERR MISSING_ARG";
        }
    }
    if (pairs->count != n) {
        return "ERR UNKNOWN_ARG";
    }
    return NULL;
}

StatusCode lex_parse_request(const char *line, Request *request) {
    memset(request, 0, sizeof(*request));
    request->status = ST_EMPTY;
    char work[512];
    if (strlen(line) >= sizeof(work)) {
        return ST_EMPTY;
    }
    strcpy(work, line);
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) {
        return ST_EMPTY;
    }
    request->status = ST_OK;
    strncpy(request->command, token, sizeof(request->command) - 1);
    for (size_t i = 0; request->command[i] != '\0'; i++) {
        request->command[i] = (char)toupper((unsigned char)request->command[i]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL || request->pairs.count >= 16) {
            request->status = ST_BAD_ARG;
            strcpy(request->error, "ERR SYNTAX");
            return request->status;
        }
        size_t key_length = (size_t)(equals - token);
        if (key_length >= sizeof(request->pairs.items[0].key) ||
            strlen(equals + 1) >= sizeof(request->pairs.items[0].value)) {
            request->status = ST_BAD_ARG;
            strcpy(request->error, "ERR SYNTAX");
            return request->status;
        }
        Pair *pair = &request->pairs.items[request->pairs.count];
        strncpy(pair->key, token, key_length);
        pair->key[key_length] = '\0';
        strcpy(pair->value, equals + 1);
        if (lex_pairs_get(&request->pairs, pair->key) != NULL) {
            request->status = ST_BAD_ARG;
            strcpy(request->error, "ERR SYNTAX");
            return request->status;
        }
        request->pairs.count++;
    }
    return request->status;
}
