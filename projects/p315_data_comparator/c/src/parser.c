#include "app.h"

Outcome ok_outcome(void) {
    Outcome out;
    memset(&out, 0, sizeof(out));
    out.ok = 1;
    return out;
}

Outcome err_outcome(const char *code) {
    Outcome out;
    memset(&out, 0, sizeof(out));
    out.ok = 0;
    snprintf(out.err, sizeof(out.err), "%s", code);
    return out;
}

static bool is_gap(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *scan = line;
    while (*scan != '\0') {
        while (*scan != '\0' && is_gap(*scan)) {
            scan += 1;
        }
        if (*scan == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = scan;
        count += 1;
        while (*scan != '\0' && !is_gap(*scan)) {
            scan += 1;
        }
        if (*scan != '\0') {
            *scan = '\0';
            scan += 1;
        }
    }
    return count;
}

bool is_name(const char *tok) {
    if (tok == NULL || tok[0] == '\0' || strlen(tok) > 24) {
        return false;
    }
    char first = tok[0];
    if (!((first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z') || first == '_')) {
        return false;
    }
    int i = 1;
    while (tok[i] != '\0') {
        char ch = tok[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_')) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_int(const char *tok, ll *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    int i = 0;
    if (tok[0] == '-' || tok[0] == '+') {
        i = 1;
    }
    int start = i;
    while (tok[i] != '\0') {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
        i += 1;
    }
    int len = i - start;
    if (len == 0 || len > 9) {
        return false;
    }
    ll val = 0;
    for (int j = start; j < i; j += 1) {
        val = val * 10 + (tok[j] - '0');
    }
    if (tok[0] == '-') {
        val = -val;
    }
    *out = val;
    return true;
}

bool parse_value(const char *tok, ll *out) {
    ll val = 0;
    if (!parse_int(tok, &val)) {
        return false;
    }
    if (val < VALUE_MIN || val > VALUE_MAX) {
        return false;
    }
    *out = val;
    return true;
}

bool parse_row_id(const char *tok, ll *out) {
    ll val = 0;
    if (!parse_int(tok, &val)) {
        return false;
    }
    if (val < 1 || val > MAX_ROW_ID) {
        return false;
    }
    *out = val;
    return true;
}

bool parse_count(const char *tok, ll *out) {
    ll val = 0;
    if (!parse_int(tok, &val)) {
        return false;
    }
    if (val < 1 || val > MAX_UNDO) {
        return false;
    }
    *out = val;
    return true;
}
