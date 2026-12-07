#include "app.h"

bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t';
}

static void copy_range(char *dst, int cap, const char *src, int start, int end) {
    int n = end - start;
    if (n < 0) {
        n = 0;
    }
    if (n >= cap) {
        n = cap - 1;
    }
    if (n > 0) {
        memcpy(dst, src + start, (size_t)n);
    }
    dst[n] = '\0';
}

void trim_copy(const char *s, char *out) {
    int begin = 0;
    int end = (int)strlen(s);
    while (begin < end && is_space_char(s[begin])) {
        begin += 1;
    }
    while (end > begin && is_space_char(s[end - 1])) {
        end -= 1;
    }
    copy_range(out, TEXT_CAP, s, begin, end);
}

void split_head(const char *line, char *cmd, char *rest) {
    char s[TEXT_CAP];
    int i = 0;
    int j = 0;
    int k = 0;
    trim_copy(line, s);
    while (s[i] != '\0' && s[i] != ' ' && s[i] != '\t') {
        i += 1;
    }
    j = i;
    while (s[j] == ' ' || s[j] == '\t') {
        j += 1;
    }
    k = (int)strlen(s);
    copy_range(cmd, TOKEN_CAP, s, 0, i);
    copy_range(rest, TEXT_CAP, s, j, k);
}

void split_args(const char *line, char *cmd, char *arg, char *text) {
    char s[TEXT_CAP];
    int i = 0;
    int j = 0;
    int k = 0;
    int m = 0;
    int t = 0;
    int n = (int)strlen(line);
    if (n > 0 && line[n - 1] == '\r') {
        n -= 1;
    }
    if (n >= TEXT_CAP) {
        n = TEXT_CAP - 1;
    }
    memcpy(s, line, (size_t)n);
    s[n] = '\0';
    while (i < n && is_space_char(s[i])) {
        i += 1;
    }
    j = i;
    while (j < n && !is_space_char(s[j])) {
        j += 1;
    }
    k = j;
    while (k < n && is_space_char(s[k])) {
        k += 1;
    }
    m = k;
    while (m < n && !is_space_char(s[m])) {
        m += 1;
    }
    t = m;
    if (t < n && is_space_char(s[t])) {
        t += 1;
    }
    copy_range(cmd, TOKEN_CAP, s, i, j);
    copy_range(arg, TOKEN_CAP, s, k, m);
    copy_range(text, TEXT_CAP, s, t, n);
}

void take_token(const char *rest, char *tok, char *tail) {
    int i = 0;
    int j = 0;
    int k = 0;
    int n = (int)strlen(rest);
    while (i < n && is_space_char(rest[i])) {
        i += 1;
    }
    j = i;
    while (j < n && !is_space_char(rest[j])) {
        j += 1;
    }
    k = j;
    while (k < n && is_space_char(rest[k])) {
        k += 1;
    }
    copy_range(tok, TOKEN_CAP, rest, i, j);
    copy_range(tail, TEXT_CAP, rest, k, n);
}

int parse_int(const char *tok, long long *value) {
    int i = 0;
    int len = (int)strlen(tok);
    bool neg = false;
    long long val = 0;
    *value = 0;
    if (len == 0 || len > 9) {
        return 0;
    }
    if (tok[0] == '+' || tok[0] == '-') {
        neg = tok[0] == '-';
        i = 1;
    }
    if (i >= len) {
        return 0;
    }
    while (i < len) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        val = val * 10 + (long long)(ch - '0');
        i += 1;
    }
    *value = neg ? -val : val;
    return 1;
}

int valid_id(const char *s) {
    int len = (int)strlen(s);
    if (len == 0 || len > MAX_ID) {
        return 0;
    }
    for (int i = 0; i < len; i += 1) {
        char ch = s[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

void collapse_ws(const char *s, char *out) {
    int n = 0;
    int begin = 0;
    int end = 0;
    bool in_str = false;
    bool prev_space = false;
    for (int i = 0; s[i] != '\0'; i += 1) {
        char ch = s[i];
        if (ch == '"') {
            in_str = !in_str;
            out[n] = ch;
            n += 1;
            prev_space = false;
        } else if (is_space_char(ch) && !in_str) {
            if (!prev_space && n > 0) {
                out[n] = ' ';
                n += 1;
            }
            prev_space = true;
        } else {
            out[n] = ch;
            n += 1;
            prev_space = false;
        }
    }
    out[n] = '\0';
    end = n;
    while (begin < end && out[begin] == ' ') {
        begin += 1;
    }
    while (end > begin && out[end - 1] == ' ') {
        end -= 1;
    }
    if (begin > 0 && end > begin) {
        memmove(out, out + begin, (size_t)(end - begin));
    }
    out[end - begin] = '\0';
}

void count_braces(const char *s, int *opens, int *closes) {
    bool in_str = false;
    bool escape = false;
    *opens = 0;
    *closes = 0;
    for (int i = 0; s[i] != '\0'; i += 1) {
        char ch = s[i];
        if (escape) {
            escape = false;
        } else if (ch == '\\' && in_str) {
            escape = true;
        } else if (ch == '"') {
            in_str = !in_str;
        } else if (!in_str) {
            if (ch == '{') {
                *opens += 1;
            } else if (ch == '}') {
                *closes += 1;
            }
        }
    }
}

int valid_lang(const char *s) {
    return strcmp(s, "py") == 0 || strcmp(s, "js") == 0 ||
           strcmp(s, "c") == 0 || strcmp(s, "cpp") == 0;
}

int valid_brace(const char *s) {
    return strcmp(s, "knr") == 0 || strcmp(s, "allman") == 0;
}
