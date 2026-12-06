#include "app.h"

int tokenize(const char *line, char tokens[][TOKEN_MAX]) {
    int ntok = 0;
    int i = 0;
    int len = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        int space = (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
                     ch == '\v' || ch == '\f');
        if (space || len >= TOKEN_MAX - 1) {
            if (len > 0 && ntok < MAX_TOKENS) {
                tokens[ntok][len] = '\0';
                ntok += 1;
            }
            len = 0;
            if (space) {
                i += 1;
                continue;
            }
        }
        if (!space && len < TOKEN_MAX - 1 && ntok < MAX_TOKENS) {
            tokens[ntok][len] = ch;
            len += 1;
        }
        i += 1;
    }
    if (len > 0 && ntok < MAX_TOKENS) {
        tokens[ntok][len] = '\0';
        ntok += 1;
    }
    return ntok;
}

void copyStr(char *dst, const char *src) {
    int i = 0;
    while (src[i] != '\0' && i < MAX_IDENT) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

int isIdent(const char *tok) {
    int len = (int)strlen(tok);
    if (len == 0 || len > MAX_IDENT) {
        return 0;
    }
    int i = 0;
    while (i < len) {
        char ch = tok[i];
        int lower = ch >= 'a' && ch <= 'z';
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        int ok = lower || upper || digit || ch == '_' || ch == '-' || ch == '.';
        if (!ok) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parseInteger(const char *tok, int lo, int hi, int *out) {
    int len = (int)strlen(tok);
    if (len == 0 || len > 12) {
        return 0;
    }
    int i = 0;
    int negative = 0;
    if (tok[0] == '-') {
        if (len == 1) {
            return 0;
        }
        negative = 1;
        i = 1;
    }
    long long value = 0;
    while (i < len) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        i += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < (long long)lo || value > (long long)hi) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int isClass(const char *tok) {
    return strcmp(tok, "cam") == 0 || strcmp(tok, "sensor") == 0 ||
           strcmp(tok, "gateway") == 0 || strcmp(tok, "hub") == 0 ||
           strcmp(tok, "lock") == 0;
}

int isVerdict(const char *tok) {
    return strcmp(tok, "ALLOW") == 0 || strcmp(tok, "DENY") == 0 ||
           strcmp(tok, "BLOCK") == 0;
}

int classBase(const char *tok) {
    int base = 0;
    if (strcmp(tok, "cam") == 0) {
        base = 40;
    } else if (strcmp(tok, "sensor") == 0) {
        base = 20;
    } else if (strcmp(tok, "gateway") == 0) {
        base = 60;
    } else if (strcmp(tok, "hub") == 0) {
        base = 30;
    } else if (strcmp(tok, "lock") == 0) {
        base = 50;
    }
    return base;
}

int argCount(int ntok, int expected) {
    return ntok == expected;
}
