#include "app.h"

int split_line(char *line, char *tokens[], int max) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (count >= max) {
            break;
        }
        tokens[count] = p;
        count += 1;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return count;
}

int is_blank(const char *line) {
    int i = 0;
    while (line[i] != '\0') {
        if (!isspace((unsigned char)line[i])) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_int(const char *tok, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    int i = 0;
    int sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (tok[i] == '\0') {
        return 0;
    }
    long long value = 0;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return 0;
        }
        i += 1;
    }
    *out = (int)(sign * (int)value);
    return 1;
}

int parse_bounded(const char *tok, int low, int high, int *out, const char **err) {
    int value = 0;
    if (!parse_int(tok, &value)) {
        *err = "ERR TYPE";
        return 0;
    }
    if (value < low || value > high) {
        *err = "ERR RANGE";
        return 0;
    }
    *out = value;
    *err = NULL;
    return 1;
}

int valid_name(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t len = strlen(tok);
    if (len < 1 || len > 31) {
        return 0;
    }
    size_t i = 0;
    while (i < len) {
        char ch = tok[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_class(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    if (strcmp(tok, "local") == 0) {
        return 1;
    }
    if (strcmp(tok, "arterial") == 0) {
        return 1;
    }
    if (strcmp(tok, "highway") == 0) {
        return 1;
    }
    if (strcmp(tok, "express") == 0) {
        return 1;
    }
    return 0;
}

int arity_of(const char *word) {
    if (strcmp(word, "ADD") == 0) {
        return 5;
    }
    if (strcmp(word, "OBS") == 0) {
        return 5;
    }
    if (strcmp(word, "DEL") == 0) {
        return 1;
    }
    if (strcmp(word, "PREDICT") == 0) {
        return 2;
    }
    if (strcmp(word, "RANK") == 0) {
        return 1;
    }
    if (strcmp(word, "QUERY") == 0) {
        return 3;
    }
    if (strcmp(word, "STATS") == 0) {
        return 1;
    }
    if (strcmp(word, "UNDO") == 0) {
        return 0;
    }
    return -1;
}

int known_command(const char *word) {
    return arity_of(word) >= 0;
}

void out_add(char *out, int cap, const char *fmt, ...) {
    int used = (int)strlen(out);
    if (used >= cap - 1) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(out + used, (size_t)(cap - used), fmt, args);
    va_end(args);
}
