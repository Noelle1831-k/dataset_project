#include "app.h"

int tokenize_line(char *line, char tokens[MAX_TOKENS][MAX_TOKEN]) {
    int count = 0;
    char *pos = line;
    while (*pos != '\0' && count < MAX_TOKENS) {
        while (*pos != '\0' && isspace((unsigned char)*pos)) {
            pos += 1;
        }
        if (*pos == '\0') {
            break;
        }
        char *start = pos;
        while (*pos != '\0' && !isspace((unsigned char)*pos)) {
            pos += 1;
        }
        size_t len = (size_t)(pos - start);
        if (len >= MAX_TOKEN) {
            len = MAX_TOKEN - 1;
        }
        memcpy(tokens[count], start, len);
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

bool valid_name(const char *tok) {
    size_t len = strlen(tok);
    if (len < 1 || len > 16) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = tok[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool valid_format(const char *tok) {
    return strcmp(tok, "csv") == 0 || strcmp(tok, "tsv") == 0 ||
           strcmp(tok, "json") == 0 || strcmp(tok, "xml") == 0;
}

bool valid_type(const char *tok) {
    return strcmp(tok, "int") == 0 || strcmp(tok, "str") == 0 || strcmp(tok, "bool") == 0;
}

bool parse_index(const char *tok, int *out) {
    size_t len = strlen(tok);
    if (len < 1 || len > 12) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; i < len; i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
        value = value * 10 + (tok[i] - '0');
    }
    if (value > 2147483647LL) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_k(const char *tok, int *out) {
    int value = 0;
    if (!parse_index(tok, &value)) {
        return false;
    }
    if (value > 1000000) {
        return false;
    }
    *out = value;
    return true;
}

bool coerce_cell(const char *raw, const char *ctype, char *out) {
    if (strcmp(raw, "NULL") == 0) {
        strcpy(out, "NULL");
        return true;
    }
    if (strcmp(ctype, "int") == 0) {
        size_t len = strlen(raw);
        size_t pos = raw[0] == '-' ? 1 : 0;
        size_t digits = len - pos;
        if (digits < 1 || digits > 9) {
            return false;
        }
        for (size_t i = pos; i < len; i += 1) {
            if (raw[i] < '0' || raw[i] > '9') {
                return false;
            }
        }
        long long value = strtoll(raw, NULL, 10);
        if (value < -1000000000LL || value > 1000000000LL) {
            return false;
        }
        snprintf(out, MAX_CELL, "%lld", value);
        return true;
    }
    if (strcmp(ctype, "bool") == 0) {
        char low[8];
        size_t len = strlen(raw);
        if (len >= sizeof(low)) {
            return false;
        }
        for (size_t i = 0; i <= len; i += 1) {
            low[i] = (char)tolower((unsigned char)raw[i]);
        }
        if (strcmp(low, "1") == 0 || strcmp(low, "true") == 0) {
            strcpy(out, "1");
            return true;
        }
        if (strcmp(low, "0") == 0 || strcmp(low, "false") == 0) {
            strcpy(out, "0");
            return true;
        }
        return false;
    }
    if (strcmp(ctype, "str") == 0) {
        size_t len = strlen(raw);
        if (len < 1 || len > 16) {
            return false;
        }
        for (size_t i = 0; i < len; i += 1) {
            char ch = raw[i];
            bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
            ok = ok || (ch >= '0' && ch <= '9') || ch == '_' || ch == '.' ||
                 ch == ':' || ch == '/' || ch == '-';
            if (!ok) {
                return false;
            }
        }
        strcpy(out, raw);
        return true;
    }
    return false;
}
