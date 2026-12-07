#include "common.h"

void lex_trim(char *text) {
    char *start = text;
    while (*start != '\0' && isspace((unsigned char)*start)) start++;
    size_t length = strlen(start);
    while (length > 0 && isspace((unsigned char)start[length - 1])) length--;
    if (start != text) memmove(text, start, length);
    text[length] = '\0';
}

int lex_split(const char *line, TokenList *out) {
    char buffer[MAX_LINE + 1];
    size_t length = strlen(line);
    if (length > MAX_LINE) return -1;
    memcpy(buffer, line, length + 1);
    out->count = 0;
    char *cursor = buffer;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
        size_t span = (size_t)(cursor - start);
        if (span > MAX_TOKEN || out->count >= MAX_TOKENS) return -1;
        memcpy(out->items[out->count].text, start, span);
        out->items[out->count].text[span] = '\0';
        out->count++;
    }
    return out->count;
}

StatusCode lex_decode_command(const char *line, char command[32], TokenList *args) {
    TokenList tokens;
    int total = lex_split(line, &tokens);
    if (total <= 0) return ST_SYNTAX;
    snprintf(command, 32, "%s", tokens.items[0].text);
    for (int i = 0; command[i] != '\0'; i++) command[i] = (char)toupper((unsigned char)command[i]);
    args->count = 0;
    for (int i = 1; i < total; i++) args->items[args->count++] = tokens.items[i];
    return ST_OK;
}

bool lex_split_kv(const TokenList *tokens, KvList *out) {
    out->count = 0;
    for (int i = 0; i < tokens->count; i++) {
        const char *text = tokens->items[i].text;
        const char *mark = strchr(text, '=');
        if (mark == NULL || mark == text || mark[1] == '\0' || strchr(mark + 1, '=') != NULL) return false;
        if (out->count >= MAX_PAIRS) return false;
        size_t key_len = (size_t)(mark - text);
        if (key_len >= 32) return false;
        for (int j = 0; j < out->count; j++) {
            if (strlen(out->items[j].key) == key_len && strncmp(out->items[j].key, text, key_len) == 0) return false;
        }
        memcpy(out->items[out->count].key, text, key_len);
        out->items[out->count].key[key_len] = '\0';
        snprintf(out->items[out->count].value, sizeof(out->items[out->count].value), "%s", mark + 1);
        out->count++;
    }
    return true;
}

const char *lex_kv_get(const KvList *kv, const char *key) {
    for (int i = 0; i < kv->count; i++) {
        if (strcmp(kv->items[i].key, key) == 0) return kv->items[i].value;
    }
    return NULL;
}

bool lex_parse_int(const char *text, int64_t *out) {
    if (text == NULL || *text == '\0') return false;
    size_t start = 0;
    int64_t sign = 1;
    if (text[0] == '-') { sign = -1; start = 1; }
    if (text[start] == '\0') return false;
    int64_t value = 0;
    for (size_t i = start; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') return false;
        int64_t digit = (int64_t)(text[i] - '0');
        if (value > (INT64_MAX - digit) / 10) return false;
        value = value * 10 + digit;
    }
    *out = sign * value;
    return true;
}

bool lex_bounded_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    if (!lex_parse_int(text, &value)) return false;
    if (value < low || value > high) return false;
    *out = value;
    return true;
}

bool lex_valid_atom(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ATOM) return false;
    for (size_t i = 0; i < length; i++) {
        char c = text[i];
        bool ok = (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') ||
                  (c >= 'a' && c <= 'z') || c == '_' || c == '-';
        if (!ok) return false;
    }
    return true;
}
