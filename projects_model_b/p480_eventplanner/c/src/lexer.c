#include "common.h"

int lex_split(char *line, char toks[MAX_TOKENS][TOKEN_LEN]) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) p++;
        if (*p == '\0') break;
        if (count == MAX_TOKENS) return -1;
        int n = 0;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (n >= TOKEN_LEN - 1) return -1;
            toks[count][n++] = *p++;
        }
        toks[count][n] = '\0';
        count++;
    }
    return count;
}

const char *lex_parse_kv(char toks[MAX_TOKENS][TOKEN_LEN], int start, int end, KV kv[], int *nkv) {
    *nkv = 0;
    for (int i = start; i < end; i++) {
        char *eq = strchr(toks[i], '=');
        if (eq == NULL || eq == toks[i] || eq[1] == '\0') return "ERR ARG";
        int klen = (int)(eq - toks[i]);
        int vlen = (int)strlen(eq + 1);
        if (klen >= 20 || vlen >= 32 || *nkv >= 12) return "ERR ARG";
        for (int j = 0; j < *nkv; j++)
            if ((int)strlen(kv[j].key) == klen && strncmp(kv[j].key, toks[i], (size_t)klen) == 0) return "ERR ARG";
        memcpy(kv[*nkv].key, toks[i], (size_t)klen);
        kv[*nkv].key[klen] = '\0';
        snprintf(kv[*nkv].val, 32, "%s", eq + 1);
        (*nkv)++;
    }
    return NULL;
}

const char *lex_check(const KV kv[], int nkv, const char *const req[], int nreq, const char *const opt[], int nopt) {
    for (int i = 0; i < nkv; i++) {
        bool allowed = false;
        for (int j = 0; j < nreq; j++) if (strcmp(kv[i].key, req[j]) == 0) allowed = true;
        for (int j = 0; j < nopt; j++) if (strcmp(kv[i].key, opt[j]) == 0) allowed = true;
        if (!allowed) return "ERR ARG";
    }
    for (int i = 0; i < nreq; i++) if (lex_get(kv, nkv, req[i]) == NULL) return "ERR ARG";
    return NULL;
}

const char *lex_get(const KV kv[], int nkv, const char *key) {
    for (int i = 0; i < nkv; i++) if (strcmp(kv[i].key, key) == 0) return kv[i].val;
    return NULL;
}

const char *lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL) return "ERR ARG";
    int len = (int)strlen(text);
    if (len == 0 || len > 9) return "ERR TYPE";
    int64_t value = 0;
    for (int i = 0; i < len; i++) {
        if (!isdigit((unsigned char)text[i])) return "ERR TYPE";
        value = value * 10 + (text[i] - '0');
    }
    if (value < low || value > high) return "ERR RANGE";
    *out = value;
    return NULL;
}

const char *lex_id(const char *text, char out[ID_LEN]) {
    int len = text == NULL ? 0 : (int)strlen(text);
    if (len == 0 || len >= ID_LEN) return "ERR ARG";
    for (int i = 0; i < len; i++) if (!(isascii((unsigned char)text[i]) && isalnum((unsigned char)text[i]))) return "ERR ARG";
    snprintf(out, ID_LEN, "%s", text);
    return NULL;
}

const char *lex_enum(const char *text, const char *const names[], int count, int *out) {
    for (int i = 0; i < count; i++) if (strcmp(text, names[i]) == 0) { *out = i; return NULL; }
    return "ERR TYPE";
}

const char *lex_cats(const char *text, int *mask) {
    *mask = 0;
    if (strcmp(text, "none") == 0) return NULL;
    char copy[64];
    snprintf(copy, sizeof(copy), "%s", text);
    char *part = copy;
    while (part != NULL && *part != '\0') {
        char *comma = strchr(part, ',');
        if (comma != NULL) {
            if (comma == part || comma[1] == '\0') return "ERR ARG";
            *comma = '\0';
        }
        int found = -1;
        for (int i = 0; i < CAT_COUNT; i++) if (strcmp(part, CAT_NAMES[i]) == 0) found = i;
        if (found < 0 || (*mask & (1 << found))) return "ERR ARG";
        *mask |= 1 << found;
        part = comma == NULL ? NULL : comma + 1;
    }
    if (*mask == 0) return "ERR ARG";
    return NULL;
}
