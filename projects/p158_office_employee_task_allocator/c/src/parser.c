#include "app.h"

void tokenize_line(char *line, Tokens *out) {
    int i = 0;
    out->count = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && (line[i] == ' ' || line[i] == '\t' ||
               line[i] == '\n' || line[i] == '\r')) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        if (out->count < MAX_TOKENS) {
            out->toks[out->count] = line + i;
        }
        out->count += 1;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' &&
               line[i] != '\n' && line[i] != '\r') {
            i += 1;
        }
        if (line[i] != '\0') {
            line[i] = '\0';
            i += 1;
        }
    }
}

int parse_int(const char *tok, long long *out) {
    size_t len = 0;
    size_t start = 0;
    size_t i = 0;
    long long value = 0;
    if (tok == NULL) {
        return 0;
    }
    len = strlen(tok);
    if (len == 0 || len > 10) {
        return 0;
    }
    if (tok[0] == '-') {
        start = 1;
        if (len == 1) {
            return 0;
        }
    }
    for (i = start; i < len; i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
    }
    for (i = start; i < len; i += 1) {
        value = value * 10 + (long long)(tok[i] - '0');
    }
    if (start == 1) {
        value = -value;
    }
    if (value < -MAX_INT || value > MAX_INT) {
        return 0;
    }
    *out = value;
    return 1;
}

int is_word(const char *tok, size_t limit) {
    size_t len = 0;
    size_t i = 0;
    if (tok == NULL) {
        return 0;
    }
    len = strlen(tok);
    if (len == 0 || len > limit) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        char ch = tok[i];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = (ch >= '0' && ch <= '9');
        if (letter || digit || ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

int parse_skills(const char *tok, char out[MAX_SKILLS][MAX_SKILL_LEN + 1], int *count) {
    char work[MAX_WORD + 1];
    size_t len = 0;
    size_t i = 0;
    size_t start = 0;
    int parts = 0;
    int n = 0;
    int j = 0;
    int seen = 0;
    int last = 0;
    if (tok == NULL) {
        return 0;
    }
    len = strlen(tok);
    if (len == 0 || len > MAX_WORD) {
        return 0;
    }
    copy_text(work, sizeof(work), tok);
    while (i <= len) {
        if (work[i] != ',' && work[i] != '\0') {
            i += 1;
            continue;
        }
        last = (work[i] == '\0');
        work[i] = '\0';
        if (!is_word(work + start, MAX_SKILL_LEN)) {
            return 0;
        }
        parts += 1;
        if (parts > MAX_SKILLS) {
            return 0;
        }
        seen = 0;
        for (j = 0; j < n; j += 1) {
            if (strcmp(out[j], work + start) == 0) {
                seen = 1;
            }
        }
        if (!seen) {
            copy_text(out[n], MAX_SKILL_LEN + 1, work + start);
            n += 1;
        }
        if (last) {
            break;
        }
        start = i + 1;
        i += 1;
    }
    *count = n;
    return 1;
}

int in_range(long long value, int low, int high) {
    return value >= (long long)low && value <= (long long)high;
}
