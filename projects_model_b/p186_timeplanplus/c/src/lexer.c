#include "common.h"

static bool is_sep(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' ||
           ch == '\r' || ch == '\v' || ch == '\f';
}

static bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool is_alnum(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           is_digit(ch);
}

static bool pair_has_key(const LexPairs *pairs, const char *key, size_t len) {
    int i;
    for (i = 0; i < pairs->n; ++i) {
        if (strlen(pairs->key[i]) == len &&
            memcmp(pairs->key[i], key, len) == 0) {
            return true;
        }
    }
    return false;
}

static bool names_contain(const char *names, const char *key, size_t len) {
    const char *p = names;
    while (*p) {
        const char *begin;
        while (*p && is_sep(*p)) {
            ++p;
        }
        if (!*p) {
            break;
        }
        begin = p;
        while (*p && !is_sep(*p)) {
            ++p;
        }
        if ((size_t)(p - begin) == len && memcmp(begin, key, len) == 0) {
            return true;
        }
    }
    return false;
}

bool lex_parse_pairs(const char *text, LexPairs *pairs) {
    const char *p = text;
    pairs->n = 0;
    while (*p) {
        const char *begin;
        const char *end;
        const char *eq = NULL;
        int eq_count = 0;
        size_t key_len;
        size_t val_len;
        int i;
        while (*p && is_sep(*p)) {
            ++p;
        }
        if (!*p) {
            break;
        }
        begin = p;
        while (*p && !is_sep(*p)) {
            ++p;
        }
        end = p;
        for (eq = begin; eq < end; ++eq) {
            if (*eq == '=') {
                ++eq_count;
            }
        }
        if (eq_count != 1 || pairs->n >= MAX_PAIRS) {
            return false;
        }
        eq = strchr(begin, '=');
        if (eq == NULL) {
            return false;
        }
        key_len = (size_t)(eq - begin);
        val_len = (size_t)(end - eq - 1);
        if (key_len == 0 || val_len == 0 ||
            key_len >= KEY_CAP || val_len >= VAL_CAP) {
            return false;
        }
        for (i = 0; i < pairs->n; ++i) {
            if (strlen(pairs->key[i]) == key_len &&
                memcmp(pairs->key[i], begin, key_len) == 0) {
                return false;
            }
        }
        memcpy(pairs->key[pairs->n], begin, key_len);
        pairs->key[pairs->n][key_len] = '\0';
        memcpy(pairs->val[pairs->n], eq + 1, val_len);
        pairs->val[pairs->n][val_len] = '\0';
        ++pairs->n;
    }
    return true;
}

bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    int64_t limit;
    int64_t remainder;
    const char *p = raw;
    if (raw == NULL || *raw == '\0') {
        return false;
    }
    limit = high / 10;
    remainder = high % 10;
    while (*p) {
        int digit;
        if (!is_digit(*p)) {
            return false;
        }
        digit = *p - '0';
        if (value > limit || (value == limit && digit > remainder)) {
            return false;
        }
        value = value * 10 + digit;
        ++p;
    }
    if (value < low) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_has(const LexPairs *pairs, const char *key) {
    int i;
    for (i = 0; i < pairs->n; ++i) {
        if (strcmp(pairs->key[i], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get(const LexPairs *pairs, const char *key) {
    int i;
    for (i = 0; i < pairs->n; ++i) {
        if (strcmp(pairs->key[i], key) == 0) {
            return pairs->val[i];
        }
    }
    return NULL;
}

bool lex_required(const LexPairs *pairs, const char *names) {
    const char *p = names;
    while (*p) {
        const char *begin;
        while (*p && is_sep(*p)) {
            ++p;
        }
        if (!*p) {
            break;
        }
        begin = p;
        while (*p && !is_sep(*p)) {
            ++p;
        }
        if (!pair_has_key(pairs, begin, (size_t)(p - begin))) {
            return false;
        }
    }
    return true;
}

bool lex_allowed(const LexPairs *pairs, const char *names) {
    int i;
    for (i = 0; i < pairs->n; ++i) {
        if (!names_contain(names, pairs->key[i], strlen(pairs->key[i]))) {
            return false;
        }
    }
    return true;
}

bool lex_valid_id(const char *raw) {
    size_t len;
    size_t i;
    if (raw == NULL) {
        return false;
    }
    len = strlen(raw);
    if (len < 1 || len > 16) {
        return false;
    }
    for (i = 0; i < len; ++i) {
        if (!is_alnum(raw[i]) && raw[i] != '_' && raw[i] != '-') {
            return false;
        }
    }
    return true;
}

bool lex_valid_title(const char *raw) {
    size_t len;
    size_t i;
    if (raw == NULL) {
        return false;
    }
    len = strlen(raw);
    if (len < 1 || len > 24) {
        return false;
    }
    for (i = 0; i < len; ++i) {
        if (!is_alnum(raw[i]) && raw[i] != '_' &&
            raw[i] != '.' && raw[i] != '-') {
            return false;
        }
    }
    return true;
}
