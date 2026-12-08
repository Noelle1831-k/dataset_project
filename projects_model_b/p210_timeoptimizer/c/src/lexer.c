#include "common.h"

bool lex_decode_id(const char *text, char *out) {
    size_t len;
    size_t i;
    if (text == NULL) {
        return false;
    }
    len = strlen(text);
    if (len == 0 || len > MAX_ID) {
        return false;
    }
    for (i = 0; i < len; ++i) {
        unsigned char ch = (unsigned char)text[i];
        if (!isalnum(ch) && ch != '_') {
            return false;
        }
    }
    memcpy(out, text, len + 1);
    return true;
}

bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    char *end = NULL;
    long long value;
    size_t i;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    for (i = 0; text[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)text[i])) {
            return false;
        }
    }
    value = strtoll(text, &end, 10);
    if (end == NULL || *end != '\0' || value < low || value > high) {
        return false;
    }
    *out = (int64_t)value;
    return true;
}

int lex_decode_flag(const char *text) {
    if (text != NULL && strcmp(text, "0") == 0) {
        return 0;
    }
    if (text != NULL && strcmp(text, "1") == 0) {
        return 1;
    }
    return -1;
}

bool lex_decode_deps(const char *text, char deps[MAX_DEPS][MAX_ID + 1], int *ndeps) {
    const char *start;
    int count = 0;
    if (text == NULL) {
        return false;
    }
    if (strcmp(text, "-") == 0) {
        *ndeps = 0;
        return true;
    }
    if (text[0] == '\0') {
        return false;
    }
    start = text;
    while (true) {
        const char *end = strchr(start, ',');
        size_t len = end == NULL ? strlen(start) : (size_t)(end - start);
        char item[MAX_VALUE];
        char ident[MAX_ID + 1];
        int i;
        if (len == 0 || len >= sizeof(item)) {
            return false;
        }
        memcpy(item, start, len);
        item[len] = '\0';
        if (!lex_decode_id(item, ident)) {
            return false;
        }
        for (i = 0; i < count; ++i) {
            if (strcmp(deps[i], ident) == 0) {
                return false;
            }
        }
        if (count >= MAX_DEPS) {
            return false;
        }
        memcpy(deps[count], ident, strlen(ident) + 1);
        ++count;
        if (end == NULL) {
            break;
        }
        start = end + 1;
    }
    *ndeps = count;
    return true;
}

ParseResult lex_parse_line(const char *line) {
    ParseResult result;
    const char *cursor = line;
    memset(&result, 0, sizeof(result));
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return result;
    }
    {
        size_t len = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (len + 1 < sizeof(result.cmd)) {
                result.cmd[len] = (char)toupper((unsigned char)*cursor);
            }
            ++len;
            ++cursor;
        }
        result.cmd[sizeof(result.cmd) - 1] = '\0';
    }
    while (true) {
        char token[MAX_VALUE * 2];
        size_t len = 0;
        char *eq;
        char *second;
        char key[MAX_KEY];
        size_t key_len;
        size_t value_len;
        int i;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (len + 1 < sizeof(token)) {
                token[len] = *cursor;
            }
            ++len;
            ++cursor;
        }
        if (len >= sizeof(token) || result.nvalues >= MAX_VALUES) {
            strcpy(result.error, "SYNTAX");
            return result;
        }
        token[len] = '\0';
        eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0') {
            strcpy(result.error, "SYNTAX");
            return result;
        }
        second = strchr(eq + 1, '=');
        if (second != NULL) {
            strcpy(result.error, "SYNTAX");
            return result;
        }
        key_len = (size_t)(eq - token);
        value_len = strlen(eq + 1);
        if (key_len == 0 || key_len >= sizeof(key) || value_len >= sizeof(result.vals[0])) {
            strcpy(result.error, "SYNTAX");
            return result;
        }
        for (i = 0; i < (int)key_len; ++i) {
            key[i] = (char)tolower((unsigned char)token[i]);
        }
        key[key_len] = '\0';
        for (i = 0; i < result.nvalues; ++i) {
            if (strcmp(result.keys[i], key) == 0) {
                strcpy(result.error, "SYNTAX");
                return result;
            }
        }
        memcpy(result.keys[result.nvalues], key, key_len + 1);
        memcpy(result.vals[result.nvalues], eq + 1, value_len + 1);
        ++result.nvalues;
    }
    return result;
}

const char *parse_value(const ParseResult *request, const char *key) {
    int i;
    for (i = 0; i < request->nvalues; ++i) {
        if (strcmp(request->keys[i], key) == 0) {
            return request->vals[i];
        }
    }
    return NULL;
}
