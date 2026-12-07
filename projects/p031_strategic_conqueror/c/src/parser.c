#include "app.h"

static const int TERRAIN_N = 5;
static const char *TERRAIN_NAMES[5] = {"PLAIN", "HILL", "FOREST", "MOUNTAIN", "FORT"};
static const int TERRAIN_MULS[5] = {100, 130, 115, 160, 200};
static const int TERRAIN_COSTS[5] = {1, 3, 2, 5, 2};
static const int UNIT_N = 3;
static const char *UNIT_NAMES[3] = {"INFANTRY", "CAVALRY", "ARCHER"};
static const int UNIT_MULS[3] = {100, 125, 110};

void tokenize(const char *line, Tokens *out) {
    out->n = 0;
    int len = (int)strlen(line);
    int i = 0;
    while (i < len) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            i += 1;
            continue;
        }
        int start = i;
        while (i < len) {
            ch = line[i];
            if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
                break;
            }
            i += 1;
        }
        if (out->n >= MAX_TOKENS) {
            break;
        }
        int n = i - start;
        if (n >= NAME_LEN) {
            n = NAME_LEN - 1;
        }
        memcpy(out->tok[out->n], line + start, (size_t)n);
        out->tok[out->n][n] = '\0';
        out->n += 1;
    }
}

void to_upper(char *s) {
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = (char)(s[i] - 32);
        }
        i += 1;
    }
}

ParseInt parse_integer(const char *tok) {
    ParseInt res;
    res.ok = 0;
    res.value = 0;
    if (tok == NULL || tok[0] == '\0') {
        return res;
    }
    int neg = 0;
    int i = 0;
    if (tok[0] == '-') {
        neg = 1;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (tok[i] == '\0') {
        return res;
    }
    int total = 0;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return res;
        }
        total = total * 10 + (ch - '0');
        i += 1;
    }
    if (neg) {
        total = -total;
    }
    res.ok = 1;
    res.value = total;
    return res;
}

ParseInt parse_nonneg(const char *tok) {
    ParseInt res = parse_integer(tok);
    if (!res.ok || res.value < 0) {
        res.ok = 0;
        res.value = 0;
    }
    return res;
}

int terrain_mul(const char *name) {
    int i = 0;
    while (i < TERRAIN_N) {
        if (strcmp(name, TERRAIN_NAMES[i]) == 0) {
            return TERRAIN_MULS[i];
        }
        i += 1;
    }
    return -1;
}

int terrain_cost(const char *name) {
    int i = 0;
    while (i < TERRAIN_N) {
        if (strcmp(name, TERRAIN_NAMES[i]) == 0) {
            return TERRAIN_COSTS[i];
        }
        i += 1;
    }
    return -1;
}

int unit_mul(const char *name) {
    int i = 0;
    while (i < UNIT_N) {
        if (strcmp(name, UNIT_NAMES[i]) == 0) {
            return UNIT_MULS[i];
        }
        i += 1;
    }
    return -1;
}

bool is_terrain(const char *name) {
    return terrain_mul(name) >= 0;
}

bool is_unit(const char *name) {
    return unit_mul(name) >= 0;
}
