#include "common.h"

int lex_tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

bool lex_valid_id(const char *text) {
    size_t len = strlen(text);
    size_t i;
    if (len < 1 || len > 24) return false;
    for (i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (!isalnum(ch) && ch != '_') return false;
    }
    return true;
}

bool lex_valid_name(const char *text) {
    size_t len = strlen(text);
    size_t i;
    if (len < 2 || len > 24) return false;
    if (!isalpha((unsigned char)text[0])) return false;
    for (i = 1; i < len; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool lex_valid_symptom(const char *text) {
    size_t len = strlen(text);
    size_t i;
    if (len < 2 || len > 12) return false;
    for (i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (i == 0) {
            if (ch < 'a' || ch > 'z') return false;
        } else if (!islower(ch) && !isdigit(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_decode_bound(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t start = 0;
    int64_t sign = 1;
    int64_t value = 0;
    size_t i;
    if (text == NULL || text[0] == '\0') return false;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        start = 1;
    }
    if (text[start] == '\0') return false;
    for (i = start; text[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (!isdigit(ch)) return false;
        value = value * 10 + (int64_t)(ch - '0');
        if (value > 1000000000LL) value = 1000000001LL;
    }
    value *= sign;
    if (value < low || value > high) return false;
    *out = value;
    return true;
}

bool lex_decode_symptoms(const char *text, char out[][P418_MAX_SYM_LEN], int *out_n) {
    char work[512];
    char *cursor;
    int parts = 0;
    int n = 0;
    int i;
    int j;
    size_t len = strlen(text);
    if (len == 0 || len >= sizeof(work)) return false;
    strcpy(work, text);
    cursor = work;
    while (true) {
        char *comma = strchr(cursor, ',');
        int duplicate = 0;
        if (comma != NULL) *comma = '\0';
        parts++;
        if (parts > P418_MAX_SYMS) return false;
        if (!lex_valid_symptom(cursor)) return false;
        for (i = 0; i < n; i++) {
            if (strcmp(out[i], cursor) == 0) duplicate = 1;
        }
        if (!duplicate) {
            strcpy(out[n], cursor);
            n++;
        }
        if (comma == NULL) break;
        cursor = comma + 1;
    }
    for (i = 1; i < n; i++) {
        char tmp[P418_MAX_SYM_LEN];
        strcpy(tmp, out[i]);
        j = i - 1;
        while (j >= 0 && strcmp(out[j], tmp) > 0) {
            strcpy(out[j + 1], out[j]);
            j--;
        }
        strcpy(out[j + 1], tmp);
    }
    *out_n = n;
    return true;
}

StatusCode lex_decode_fields(char *tokens[], int ntok, Field out[], int *out_n) {
    int count = 0;
    int i;
    int j;
    if (ntok <= 0) return ST_SYNTAX;
    for (i = 0; i < ntok; i++) {
        char *eq = strchr(tokens[i], '=');
        char *key;
        size_t key_len;
        if (eq == NULL) return ST_BAD_FIELD;
        key = tokens[i];
        key_len = (size_t)(eq - tokens[i]);
        if (key_len >= sizeof(out[count].key)) return ST_BAD_FIELD;
        memcpy(out[count].key, key, key_len);
        out[count].key[key_len] = '\0';
        if (strcmp(out[count].key, "acuity") != 0 &&
            strcmp(out[count].key, "weight") != 0 &&
            strcmp(out[count].key, "symptoms") != 0) {
            return ST_BAD_FIELD;
        }
        for (j = 0; j < count; j++) {
            if (strcmp(out[j].key, out[count].key) == 0) return ST_BAD_FIELD;
        }
        out[count].value = eq + 1;
        count++;
    }
    *out_n = count;
    return ST_OK;
}
