#include "app.h"

#include <ctype.h>

int set_error(Error *err, const char *code) {
    snprintf(err->code, sizeof(err->code), "%s", code);
    return 0;
}

int append_str(char *out, int cap, int *len, const char *text) {
    int room = cap - *len - 1;
    int want = (int)strlen(text);
    if (want > room) {
        want = room;
    }
    if (want > 0) {
        memcpy(out + *len, text, (size_t)want);
        *len += want;
    }
    out[*len] = '\0';
    return *len;
}

int tokenize(char *line, char **tokens, int max) {
    int count = 0;
    int pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        if (count >= max) {
            break;
        }
        tokens[count] = line + pos;
        count += 1;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] != '\0') {
            line[pos] = '\0';
            pos += 1;
        }
    }
    return count;
}

int need_args(int argc, int count, Error *err) {
    if (argc != count) {
        return set_error(err, "ERR ARGS");
    }
    return 1;
}

int parse_int(const char *raw, int low, int high, int *out, Error *err) {
    if (raw == NULL) {
        return set_error(err, "ERR ARGS");
    }
    int len = (int)strlen(raw);
    if (len < 1 || len > 12) {
        return set_error(err, "ERR ARGS");
    }
    int sign = 1;
    int index = 0;
    if (raw[0] == '-') {
        sign = -1;
        index = 1;
    } else if (raw[0] == '+') {
        index = 1;
    }
    if (index >= len) {
        return set_error(err, "ERR ARGS");
    }
    long long value = 0;
    while (index < len) {
        char ch = raw[index];
        if (ch < '0' || ch > '9') {
            return set_error(err, "ERR ARGS");
        }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return set_error(err, "ERR RANGE");
    }
    *out = (int)value;
    return 1;
}

int parse_id(const char *raw, char *dst, Error *err) {
    int len = raw == NULL ? 0 : (int)strlen(raw);
    if (len < 1 || len > 16) {
        return set_error(err, "ERR ID");
    }
    for (int i = 0; i < len; i += 1) {
        char ch = raw[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return set_error(err, "ERR ID");
        }
    }
    memcpy(dst, raw, (size_t)len);
    dst[len] = '\0';
    return 1;
}

int parse_name(const char *raw, char *dst, Error *err) {
    int len = raw == NULL ? 0 : (int)strlen(raw);
    if (len < 1 || len > 32) {
        return set_error(err, "ERR NAME");
    }
    for (int i = 0; i < len; i += 1) {
        unsigned char code = (unsigned char)raw[i];
        if (code < 33 || code > 126) {
            return set_error(err, "ERR NAME");
        }
    }
    memcpy(dst, raw, (size_t)len);
    dst[len] = '\0';
    return 1;
}

int parse_status(const char *raw, int *out, Error *err) {
    if (strcmp(raw, "OK") == 0) {
        *out = 1;
        return 1;
    }
    if (strcmp(raw, "SKIP") == 0) {
        *out = 0;
        return 1;
    }
    return set_error(err, "ERR ARGS");
}
