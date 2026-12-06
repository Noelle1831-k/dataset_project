#include "app.h"

void app_copy_str(char *dst, int cap, const char *src) {
    int len;
    if (cap <= 0) {
        return;
    }
    len = (int)strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, (size_t)len);
    dst[len] = '\0';
}

void prs_head_rest(const char *line, char *cmd, int cmd_cap, char *rest, int rest_cap) {
    const char *p = line;
    const char *start;
    int len;
    while (*p == ' ' || *p == '\t') {
        p += 1;
    }
    if (*p == '\0') {
        cmd[0] = '\0';
        rest[0] = '\0';
        return;
    }
    start = p;
    while (*p != '\0' && *p != ' ' && *p != '\t') {
        p += 1;
    }
    len = (int)(p - start);
    if (len >= cmd_cap) {
        len = cmd_cap - 1;
    }
    memcpy(cmd, start, (size_t)len);
    cmd[len] = '\0';
    while (*p == ' ' || *p == '\t') {
        p += 1;
    }
    len = (int)strlen(p);
    if (len >= rest_cap) {
        len = rest_cap - 1;
    }
    memcpy(rest, p, (size_t)len);
    rest[len] = '\0';
}

int prs_split_fields(const char *rest, int want, char fields[][MAX_FIELD_LEN], int field_cap, char *tail, int tail_cap) {
    const char *p = rest;
    int count = 0;
    int len;
    while (count < want && count < field_cap) {
        while (*p == ' ' || *p == '\t') {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        len = 0;
        while (p[len] != '\0' && p[len] != ' ' && p[len] != '\t') {
            len += 1;
        }
        if (len >= MAX_FIELD_LEN) {
            len = MAX_FIELD_LEN - 1;
        }
        memcpy(fields[count], p, (size_t)len);
        fields[count][len] = '\0';
        while (*p != '\0' && *p != ' ' && *p != '\t') {
            p += 1;
        }
        count += 1;
    }
    while (*p == ' ' || *p == '\t') {
        p += 1;
    }
    len = (int)strlen(p);
    if (len >= tail_cap) {
        len = tail_cap - 1;
    }
    memcpy(tail, p, (size_t)len);
    tail[len] = '\0';
    return count;
}

int prs_parse_int(const char *tok, long long *out) {
    int start = 0;
    int neg = 0;
    int digits = 0;
    long long value = 0;
    if (tok[0] == '\0') {
        return 0;
    }
    if (tok[0] == '-') {
        neg = 1;
        start = 1;
    } else if (tok[0] == '+') {
        return 0;
    }
    if (tok[start] == '\0') {
        return 0;
    }
    while (tok[start + digits] != '\0') {
        char ch = tok[start + digits];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        digits += 1;
        if (digits > 14) {
            return 0;
        }
    }
    if (value > MAX_ABS_INT) {
        return 0;
    }
    *out = neg ? -value : value;
    return 1;
}

int prs_parse_non_negative(const char *tok, long long *out) {
    long long value = 0;
    if (!prs_parse_int(tok, &value)) {
        return 0;
    }
    if (value < 0) {
        return 0;
    }
    *out = value;
    return 1;
}

int prs_valid_id(const char *tok) {
    int i;
    int len = (int)strlen(tok);
    if (len < 1 || len > MAX_ID_LEN) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        char ch = tok[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (digit || upper || lower || ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

int prs_valid_region(const char *tok) {
    return prs_valid_id(tok);
}

int prs_valid_name(const char *text) {
    int i;
    int len = (int)strlen(text);
    if (len < 1 || len > MAX_NAME_LEN) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        unsigned char code = (unsigned char)text[i];
        if (code < 32 || code == 127) {
            return 0;
        }
    }
    return 1;
}
