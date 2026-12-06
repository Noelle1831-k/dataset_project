#include "app.h"

#include <ctype.h>

const char *const TENSES[] = {"pres", "pret", "fut", "impf", "subj"};
const char *const PERSONS[] = {"1s", "2s", "3s", "1p", "2p", "3p"};
const char *const GROUPS[] = {"ar", "er", "ir", "irr"};
const char *const LANGS[] = {"es", "fr", "it", "pt"};

int split_tokens(char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int n = 0;
    size_t pos = 0;
    size_t len = strlen(line);
    while (pos < len) {
        while (pos < len && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (pos >= len) {
            break;
        }
        if (n >= max_tokens - 1) {
            strcpy(tokens[max_tokens - 1], "$");
            return max_tokens;
        }
        size_t start = pos;
        while (pos < len && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        size_t width = pos - start;
        if (width >= MAX_TOKEN - 1) {
            width = MAX_TOKEN - 1;
        }
        memcpy(tokens[n], line + start, width);
        tokens[n][width] = '\0';
        n += 1;
    }
    return n;
}

int is_word(const char *tok, int lo, int hi) {
    int n = (int)strlen(tok);
    if (n < lo || n > hi) {
        return 0;
    }
    for (int i = 0; i < n; i += 1) {
        if (tok[i] < 'a' || tok[i] > 'z') {
            return 0;
        }
    }
    return 1;
}

int is_id(const char *tok) {
    int n = (int)strlen(tok);
    if (n < 1 || n > 16) {
        return 0;
    }
    if (tok[0] < 'a' || tok[0] > 'z') {
        return 0;
    }
    for (int i = 1; i < n; i += 1) {
        char ch = tok[i];
        bool low = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!low && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int find_index(const char *tok, const char *const *table, int n) {
    for (int i = 0; i < n; i += 1) {
        if (strcmp(table[i], tok) == 0) {
            return i;
        }
    }
    return -1;
}

int is_lang(const char *tok) {
    return find_index(tok, LANGS, 4) >= 0;
}

int is_group(const char *tok) {
    return find_index(tok, GROUPS, 4) >= 0;
}

int is_tense(const char *tok) {
    return find_index(tok, TENSES, 5) >= 0;
}

int is_person(const char *tok) {
    return find_index(tok, PERSONS, 6) >= 0;
}

int is_key(const char *tok) {
    return strcmp(tok, "stem") == 0 || strcmp(tok, "inf") == 0 ||
           strcmp(tok, "group") == 0;
}

int parse_range(const char *tok, int lo, int hi, int *out) {
    int total = 0;
    if (tok[0] == '\0') {
        return 0;
    }
    for (int i = 0; tok[i] != '\0'; i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        total = total * 10 + (ch - '0');
        if (total > hi) {
            return 0;
        }
    }
    if (total < lo) {
        return 0;
    }
    *out = total;
    return 1;
}
