#include "common.h"

static bool lex_copy(char *dst, size_t cap, const char *src)
{
    size_t len = strlen(src);
    if (len >= cap) {
        return false;
    }
    memcpy(dst, src, len + 1);
    return true;
}

int lex_split_words(const char *line, char words[][QS_WORD_MAX], int max_words)
{
    int count = 0;
    const char *at = line;
    while (*at != '\0') {
        while (*at != '\0' && isspace((unsigned char)*at)) {
            at++;
        }
        if (*at == '\0') {
            break;
        }
        const char *start = at;
        while (*at != '\0' && !isspace((unsigned char)*at)) {
            at++;
        }
        size_t len = (size_t)(at - start);
        if (count >= max_words || len >= QS_WORD_MAX) {
            return -1;
        }
        memcpy(words[count], start, len);
        words[count][len] = '\0';
        count++;
    }
    return count;
}

bool lex_parse_pairs(char words[][QS_WORD_MAX], int count, PairList *pairs)
{
    pairs->count = 0;
    for (int i = 0; i < count; i++) {
        char *equals = strchr(words[i], '=');
        if (equals == NULL) {
            return false;
        }
        size_t key_len = (size_t)(equals - words[i]);
        const char *value = equals + 1;
        if (key_len == 0 || *value == '\0') {
            return false;
        }
        if (key_len > QS_KEY_MAX || strlen(value) > QS_VALUE_MAX) {
            return false;
        }
        if (pairs->count >= QS_MAX_PAIRS) {
            return false;
        }
        for (int j = 0; j < pairs->count; j++) {
            if (strncmp(pairs->items[j].key, words[i], key_len) == 0 &&
                pairs->items[j].key[key_len] == '\0') {
                return false;
            }
        }
        words[i][key_len] = '\0';
        Pair *pair = &pairs->items[pairs->count];
        if (!lex_copy(pair->key, sizeof(pair->key), words[i]) ||
            !lex_copy(pair->value, sizeof(pair->value), value)) {
            return false;
        }
        pairs->count++;
    }
    return true;
}

const char *lex_get(const PairList *pairs, const char *key)
{
    for (int i = 0; i < pairs->count; i++) {
        if (strcmp(pairs->items[i].key, key) == 0) {
            return pairs->items[i].value;
        }
    }
    return NULL;
}

bool lex_unknown_keys(const PairList *pairs, const char *const *allowed,
                      int allowed_count)
{
    for (int i = 0; i < pairs->count; i++) {
        bool known = false;
        for (int j = 0; j < allowed_count; j++) {
            if (strcmp(pairs->items[i].key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return true;
        }
    }
    return false;
}

bool lex_parse_uint(const char *text, int64_t *value)
{
    if (text == NULL) {
        return false;
    }
    size_t len = strlen(text);
    if (len == 0 || len > 9) {
        return false;
    }
    int64_t total = 0;
    for (size_t i = 0; i < len; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        total = total * 10 + (text[i] - '0');
    }
    *value = total;
    return true;
}

bool lex_decode_uint(const PairList *pairs, const char *key,
                     int64_t low, int64_t high, int64_t *value)
{
    const char *text = lex_get(pairs, key);
    int64_t parsed = 0;
    if (text == NULL || !lex_parse_uint(text, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

void lex_upper(const char *src, char *dst, size_t cap)
{
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = (char)toupper((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}
