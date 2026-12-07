#include "app.h"

int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
        return 1;
    }
    if (ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

int tokenize_line(const char *line, char *work, char **tokens, int max_tokens) {
    size_t n = strlen(line);
    int count = 0;
    size_t i = 0;
    if (n >= (size_t)LINE_MAX_LEN) {
        n = (size_t)LINE_MAX_LEN - 1;
    }
    memcpy(work, line, n);
    work[n] = '\0';
    while (i < n && count < max_tokens) {
        while (i < n && is_space_char(work[i])) {
            i += 1;
        }
        if (i >= n) {
            break;
        }
        size_t start = i;
        while (i < n && !is_space_char(work[i])) {
            i += 1;
        }
        if (i < n) {
            work[i] = '\0';
            i += 1;
        }
        tokens[count] = &work[start];
        count += 1;
    }
    return count;
}

bool is_digit_run(const char *tok) {
    size_t i = 0;
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    while (tok[i] != '\0') {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_integer(const char *tok, long long *out_value) {
    size_t idx = 0;
    long long sign = 1;
    long long value = 0;
    int digits = 0;
    size_t len = 0;
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    len = strlen(tok);
    if (tok[0] == '-') {
        sign = -1;
        idx = 1;
    }
    if (idx >= len) {
        return false;
    }
    if (len - idx > 12) {
        return false;
    }
    while (idx < len) {
        char ch = tok[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        digits += 1;
        idx += 1;
    }
    if (digits == 0) {
        return false;
    }
    *out_value = sign * value;
    return true;
}

bool valid_id(const char *tok) {
    size_t i = 0;
    size_t len = 0;
    if (tok == NULL) {
        return false;
    }
    len = strlen(tok);
    if (len == 0 || len > (size_t)MAX_ID_LEN) {
        return false;
    }
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            i += 1;
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            i += 1;
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            i += 1;
            continue;
        }
        if (ch == '_' || ch == '-') {
            i += 1;
            continue;
        }
        return false;
    }
    return true;
}

Parsed classify_int(const char *tok, long long lo, long long hi) {
    Parsed parsed;
    long long value = 0;
    parsed.code = PARSE_TYPE;
    parsed.value = 0;
    if (!parse_integer(tok, &value)) {
        return parsed;
    }
    if (value < lo || value > hi) {
        parsed.code = PARSE_RANGE;
        parsed.value = value;
        return parsed;
    }
    parsed.code = PARSE_OK;
    parsed.value = value;
    return parsed;
}

const char *parse_code_label(int code) {
    if (code == PARSE_TYPE) {
        return "TYPE";
    }
    if (code == PARSE_RANGE) {
        return "RANGE";
    }
    return "OK";
}

void out_reset(Out *out) {
    out->count = 0;
    out->text[0][0] = '\0';
}

void out_add(Out *out, const char *text) {
    if (out->count >= OUT_CAP) {
        return;
    }
    snprintf(out->text[out->count], OUT_LEN, "%s", text);
    out->count += 1;
}

void out_addf(Out *out, const char *format, ...) {
    va_list args;
    if (out->count >= OUT_CAP) {
        return;
    }
    va_start(args, format);
    vsnprintf(out->text[out->count], OUT_LEN, format, args);
    va_end(args);
    out->count += 1;
}

bool word_equals(const char *word, const char *upper_target) {
    size_t i = 0;
    while (word[i] != '\0' || upper_target[i] != '\0') {
        char ch = word[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        if (ch != upper_target[i]) {
            return false;
        }
        i += 1;
    }
    return true;
}
