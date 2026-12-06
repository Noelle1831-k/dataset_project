#include "app.h"

int tokenize(const char *line, char toks[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    int pos = 0;
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            if (pos > 0) {
                toks[count][pos] = '\0';
                count += 1;
                pos = 0;
                if (count >= max_tokens) {
                    return count;
                }
            }
        } else if (pos < TOKEN_MAX - 1) {
            toks[count][pos] = ch;
            pos += 1;
        }
        i += 1;
    }
    if (pos > 0 && count < max_tokens) {
        toks[count][pos] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *tok, int *out) {
    int i = 0;
    int sign = 1;
    long long value = 0;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    if (tok[0] == '+' || tok[0] == '-') {
        if (tok[0] == '-') {
            sign = -1;
        }
        i = 1;
    }
    if (tok[i] == '\0') {
        return 0;
    }
    while (tok[i] != '\0') {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
        value = value * 10 + (tok[i] - '0');
        if (value > 1000000000LL) {
            value = 1000000000LL;
        }
        i += 1;
    }
    *out = (int)(sign * value);
    return 1;
}

int clamp_value(int value, int low, int high) {
    if (value < low) {
        return low;
    } else if (value > high) {
        return high;
    }
    return value;
}

int valid_modality(const char *tok) {
    if (strcmp(tok, "CT") == 0) {
        return 1;
    }
    if (strcmp(tok, "MRI") == 0) {
        return 1;
    }
    if (strcmp(tok, "XR") == 0) {
        return 1;
    }
    if (strcmp(tok, "US") == 0) {
        return 1;
    }
    return 0;
}

int valid_field(const char *tok) {
    if (strcmp(tok, "area") == 0) {
        return 1;
    }
    if (strcmp(tok, "contrast") == 0) {
        return 1;
    }
    if (strcmp(tok, "margin") == 0) {
        return 1;
    }
    if (strcmp(tok, "count") == 0) {
        return 1;
    }
    return 0;
}

const char *tier_of(int sev_bp) {
    if (sev_bp >= 8000) {
        return "CRITICAL";
    } else if (sev_bp >= 6000) {
        return "HIGH";
    } else if (sev_bp >= 4000) {
        return "MODERATE";
    } else if (sev_bp >= 2000) {
        return "LOW";
    }
    return "MINIMAL";
}

int severity_bp(int area, int contrast, int margin, int count) {
    long long base = (long long)area * 3 + (long long)contrast * 2 + (long long)margin * 4;
    long long unit = base / 10;
    long long scaled = unit;
    if (count > 1) {
        scaled = unit * (long long)count;
    }
    if (scaled > BP_MAX) {
        scaled = BP_MAX;
    }
    if (scaled < 0) {
        scaled = 0;
    }
    return (int)scaled;
}

int is_malignant(int area, int contrast, int margin) {
    if (contrast >= 7000 && margin <= 2500 && area >= 500) {
        return 1;
    }
    return 0;
}

void copy_id(char *dst, const char *src) {
    int i = 0;
    while (src[i] != '\0' && i < ID_MAX - 1) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}
