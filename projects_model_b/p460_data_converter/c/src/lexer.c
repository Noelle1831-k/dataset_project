#include "common.h"

static bool ascii_alnum(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
        || (ch >= '0' && ch <= '9');
}

bool lex_split(const char *line, Tokens *out) {
    out->count = 0;
    const char *pos = line;
    while (*pos != '\0') {
        while (*pos != '\0' && isspace((unsigned char)*pos)) ++pos;
        if (*pos == '\0') break;
        if (out->count >= MAX_TOKENS) return false;
        size_t len = 0;
        while (*pos != '\0' && !isspace((unsigned char)*pos)) {
            if (len + 1 >= MAX_TOKEN) return false;
            out->items[out->count][len++] = *pos++;
        }
        out->items[out->count][len] = '\0';
        ++out->count;
    }
    return true;
}

bool lex_parts(const char *text, char delim, Parts *out) {
    out->count = 0;
    const char *start = text;
    while (true) {
        if (out->count >= MAX_COLS) return false;
        const char *at = strchr(start, delim);
        const size_t len = at == NULL ? strlen(start) : (size_t)(at - start);
        if (len + 1 >= MAX_TOKEN) return false;
        memcpy(out->items[out->count], start, len);
        out->items[out->count][len] = '\0';
        ++out->count;
        if (at == NULL) break;
        start = at + 1;
    }
    return true;
}

void lex_lower(const char *text, char *out) {
    size_t i = 0;
    for (; text[i] != '\0' && i + 1 < MAX_TOKEN; ++i) {
        out[i] = (char)tolower((unsigned char)text[i]);
    }
    out[i] = '\0';
}

void lex_upper(const char *text, char *out) {
    size_t i = 0;
    for (; text[i] != '\0' && i + 1 < MAX_TOKEN; ++i) {
        out[i] = (char)toupper((unsigned char)text[i]);
    }
    out[i] = '\0';
}

bool lex_int(const char *text, int64_t *out, int64_t low, int64_t high) {
    if (text == NULL || text[0] == '\0') return false;
    size_t pos = 0;
    const bool negative = text[0] == '-';
    if (negative) pos = 1;
    if (text[pos] == '\0') return false;
    int64_t parsed = 0;
    for (; text[pos] != '\0'; ++pos) {
        if (text[pos] < '0' || text[pos] > '9') return false;
        parsed = parsed * 10 + (text[pos] - '0');
        if (parsed > high) return false;
    }
    if (negative) parsed = -parsed;
    if (parsed < low || parsed > high) return false;
    *out = parsed;
    return true;
}

bool lex_ident(const char *text, int maxlen, char *out) {
    if (text == NULL || text[0] == '\0' || (int)strlen(text) > maxlen) return false;
    for (size_t i = 0; text[i] != '\0'; ++i) {
        if (!ascii_alnum(text[i]) && text[i] != '_' && text[i] != '-') return false;
    }
    memcpy(out, text, strlen(text) + 1);
    return true;
}

bool lex_name(const char *text, int maxlen, char *out) {
    if (text == NULL || text[0] == '\0' || (int)strlen(text) > maxlen) return false;
    for (size_t i = 0; text[i] != '\0'; ++i) {
        if (!ascii_alnum(text[i]) && text[i] != '_') return false;
    }
    memcpy(out, text, strlen(text) + 1);
    return true;
}

bool lex_format(const char *text, char *out) {
    char lower[MAX_TOKEN];
    lex_lower(text, lower);
    if (strcmp(lower, "csv") != 0 && strcmp(lower, "json") != 0
        && strcmp(lower, "xml") != 0) return false;
    memcpy(out, lower, strlen(lower) + 1);
    return true;
}

int lex_type(const char *text) {
    if (strcmp(text, "int") == 0) return KIND_INT;
    if (strcmp(text, "str") == 0) return KIND_STR;
    if (strcmp(text, "bool") == 0) return KIND_BOOL;
    return -1;
}

bool lex_valid_str(const char *text) {
    if (text == NULL || text[0] == '\0' || strlen(text) > 32) return false;
    for (size_t i = 0; text[i] != '\0'; ++i) {
        const char ch = text[i];
        const bool punctuation = ch == '_' || ch == '.' || ch == ':'
            || ch == '/' || ch == '-';
        if (!ascii_alnum(ch) && !punctuation) return false;
    }
    return true;
}

bool lex_bool(const char *text, char *out) {
    char lower[MAX_TOKEN];
    lex_lower(text, lower);
    if (strcmp(lower, "true") == 0 || strcmp(lower, "1") == 0
        || strcmp(lower, "yes") == 0) {
        strcpy(out, "true");
        return true;
    }
    if (strcmp(lower, "false") == 0 || strcmp(lower, "0") == 0
        || strcmp(lower, "no") == 0) {
        strcpy(out, "false");
        return true;
    }
    return false;
}

int64_t lex_trunc_div(int64_t total, int64_t count) {
    return count <= 0 ? 0 : total / count;
}

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ERR ARG";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EXISTS: return "ERR EXISTS";
        case ST_TYPE: return "ERR TYPE";
        case ST_EMPTY: return "ERR EMPTY";
        case ST_LIMIT: return "ERR LIMIT";
        case ST_SYNTAX: break;
    }
    return "ERR SYNTAX";
}
