#include "app.h"

void buffer_init(Buffer *b) {
    b->len = 0;
    b->data[0] = '\0';
}

int buffer_add(Buffer *b, const char *text) {
    size_t add = strlen(text);
    if (b->len + add + 1 > OUT_CAP) {
        return 0;
    }
    memcpy(b->data + b->len, text, add);
    b->len += add;
    b->data[b->len] = '\0';
    return 1;
}

int buffer_add_int(Buffer *b, int value) {
    char tmp[24];
    snprintf(tmp, sizeof(tmp), "%d", value);
    return buffer_add(b, tmp);
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p) != 0) {
            ++p;
        }
        if (*p == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return count + 1;
        }
        tokens[count] = p;
        count += 1;
        while (*p != '\0' && isspace((unsigned char)*p) == 0) {
            ++p;
        }
        if (*p != '\0') {
            *p = '\0';
            ++p;
        }
    }
    return count;
}

void to_upper(const char *src, char *dst) {
    size_t i = 0;
    while (src[i] != '\0' && i < 31) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dst[i] = ch;
        ++i;
    }
    dst[i] = '\0';
}

int parse_int(const char *token, int *out, const char **err) {
    size_t i = 0;
    long long value = 0;
    if (token == NULL || token[0] == '\0') {
        *err = "ARG";
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        i = 1;
    }
    if (token[i] == '\0') {
        *err = "ARG";
        return 0;
    }
    while (token[i] != '\0') {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            *err = "ARG";
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 2147483647LL) {
            *err = "ARG";
            return 0;
        }
        i += 1;
    }
    if (token[0] == '-') {
        value = -value;
    }
    *out = (int)value;
    return 1;
}

int parse_zone(const char *token, int *out, const char **err) {
    int zone = 0;
    if (!parse_int(token, &zone, err)) {
        return 0;
    }
    if (zone < 0 || zone >= ZONE_COUNT) {
        *err = "ZONE";
        return 0;
    }
    *out = zone;
    return 1;
}

int parse_id(const char *token, char *out, const char **err) {
    size_t i = 0;
    if (token == NULL) {
        *err = "ARG";
        return 0;
    }
    while (token[i] != '\0') {
        char ch = token[i];
        char low = ch;
        if (low >= 'A' && low <= 'Z') {
            low = (char)(low + 32);
        }
        if (!(low >= 'a' && low <= 'z') && !(ch >= '0' && ch <= '9') &&
            ch != '_' && ch != '-') {
            *err = "ARG";
            return 0;
        }
        if (i >= MAX_ID_LEN) {
            *err = "ARG";
            return 0;
        }
        out[i] = ch;
        i += 1;
    }
    out[i] = '\0';
    return 1;
}

int parse_action(const char *token, char *out, const char **err) {
    char up[32];
    to_upper(token, up);
    if (strcmp(up, "ATTACK") == 0 || strcmp(up, "EVADE") == 0 ||
        strcmp(up, "SCAVENGE") == 0 || strcmp(up, "REST") == 0) {
        strcpy(out, up);
        return 1;
    }
    *err = "ACT";
    return 0;
}

int require_tokens(int count, int expected, const char **err) {
    if (count != expected) {
        *err = "ARG";
        return 0;
    }
    return 1;
}
