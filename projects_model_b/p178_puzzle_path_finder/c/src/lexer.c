#include "common.h"

void lex_tokenize(const char *line, LexLine *out) {
    const char *p = line;
    int n = 0;
    out->count = 0;
    while (*p != '\0' && n < MAX_TOKENS) {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        const char *start = p;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p++;
        }
        size_t len = (size_t)(p - start);
        if (len >= TOKEN_MAX) {
            len = TOKEN_MAX - 1;
        }
        memcpy(out->tokens[n], start, len);
        out->tokens[n][len] = '\0';
        n++;
    }
    out->count = n;
}

bool lex_is_comment(const LexLine *line) {
    return line->count > 0 && line->tokens[0][0] == '#';
}

int lex_split_pairs(const LexLine *line, Pair *pairs, int *npairs,
                    char *command, size_t command_size) {
    size_t clen = strlen(line->tokens[0]);
    if (clen >= command_size) {
        return 0;
    }
    for (size_t i = 0; i <= clen; i++) {
        command[i] = (char)toupper((unsigned char)line->tokens[0][i]);
    }
    int count = 0;
    for (int i = 1; i < line->count; i++) {
        const char *tok = line->tokens[i];
        const char *cut = strchr(tok, '=');
        if (cut == NULL || cut == tok || cut[1] == '\0') {
            return 0;
        }
        size_t klen = (size_t)(cut - tok);
        size_t vlen = strlen(cut + 1);
        if (klen >= KEY_MAX || vlen >= TOKEN_MAX) {
            return 0;
        }
        for (size_t j = 0; j < klen; j++) {
            pairs[count].key[j] = (char)tolower((unsigned char)tok[j]);
        }
        pairs[count].key[klen] = '\0';
        memcpy(pairs[count].val, cut + 1, vlen + 1);
        count++;
    }
    *npairs = count;
    return 1;
}

int lex_decode_int(const char *raw, long long *value) {
    if (raw == NULL || *raw == '\0') {
        return 0;
    }
    const char *body = raw;
    if (*body == '+' || *body == '-') {
        body++;
    }
    if (*body == '\0') {
        return 0;
    }
    long long acc = 0;
    for (const char *p = body; *p != '\0'; p++) {
        if (*p < '0' || *p > '9') {
            return 0;
        }
        acc = acc * 10 + (long long)(*p - '0');
        if (acc > INT_LIMIT) {
            return 0;
        }
    }
    *value = (*raw == '-') ? -acc : acc;
    return 1;
}

int lex_decode_ident(const char *raw, char *out, size_t out_size) {
    if (raw == NULL || *raw == '\0') {
        return 0;
    }
    size_t len = strlen(raw);
    if (len > ID_MAX || len >= out_size) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        if (!isalnum((unsigned char)raw[i]) && raw[i] != '_' && raw[i] != '-') {
            return 0;
        }
    }
    memcpy(out, raw, len + 1);
    return 1;
}

int lex_decode_cell(const char *raw, int *x, int *y) {
    const char *cut = strchr(raw, ',');
    if (cut == NULL || cut == raw || cut[1] == '\0') {
        return 0;
    }
    char left[TOKEN_MAX];
    char right[TOKEN_MAX];
    size_t llen = (size_t)(cut - raw);
    size_t rlen = strlen(cut + 1);
    if (llen >= TOKEN_MAX || rlen >= TOKEN_MAX) {
        return 0;
    }
    memcpy(left, raw, llen);
    left[llen] = '\0';
    memcpy(right, cut + 1, rlen + 1);
    long long lv = 0;
    long long rv = 0;
    if (!lex_decode_int(left, &lv) || !lex_decode_int(right, &rv)) {
        return 0;
    }
    *x = (int)lv;
    *y = (int)rv;
    return 1;
}

const char *lex_lookup(const Pair *pairs, int npairs, const char *key) {
    const char *found = NULL;
    for (int i = 0; i < npairs; i++) {
        if (strcmp(pairs[i].key, key) == 0) {
            found = pairs[i].val;
        }
    }
    return found;
}

bool lex_reject_unknown(const Pair *pairs, int npairs,
                        const char *const *allowed, int allowed_count) {
    for (int i = 0; i < npairs; i++) {
        bool known = false;
        for (int j = 0; j < allowed_count; j++) {
            if (strcmp(pairs[i].key, allowed[j]) == 0) {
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
