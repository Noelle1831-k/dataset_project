#include "common.h"

int lex_split(char *line, char tokens[][LEX_TOKEN_MAX], int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            ++p;
        }
        if (*p == '\0') {
            break;
        }
        int len = 0;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (len < LEX_TOKEN_MAX - 1) {
                tokens[count][len] = *p;
                ++len;
            }
            ++p;
        }
        tokens[count][len] = '\0';
        if (count + 1 < max_tokens) {
            ++count;
        }
    }
    return count;
}

StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return ST_BAD_INT;
    }
    const char *p = text;
    bool negative = false;
    if (*p == '+' || *p == '-') {
        negative = *p == '-';
        ++p;
    }
    if (*p == '\0') {
        return ST_BAD_INT;
    }
    int64_t value = 0;
    while (*p != '\0') {
        if (*p < '0' || *p > '9') {
            return ST_BAD_INT;
        }
        int digit = *p - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return ST_RANGE;
        }
        value = value * 10 + digit;
        ++p;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

bool lex_valid_id(const char *text) {
    size_t len = strlen(text);
    if (len < 1 || len > ID_MAX) {
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = text[i];
        bool okay = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!okay) {
            return false;
        }
    }
    return true;
}

bool lex_role(const char *text, char *role) {
    size_t len = strlen(text);
    if (len > 7) {
        return false;
    }
    for (size_t i = 0; i <= len; ++i) {
        role[i] = (char)toupper((unsigned char)text[i]);
    }
    return strcmp(role, "ASSAULT") == 0 || strcmp(role, "RECON") == 0 ||
           strcmp(role, "SUPPORT") == 0;
}

StatusCode lex_key_value(const char *token, char *key, char *value) {
    const char *split = strchr(token, '=');
    if (split == NULL) {
        return ST_SYNTAX;
    }
    size_t key_len = (size_t)(split - token);
    if (key_len == 0 || key_len >= LEX_TOKEN_MAX || split[1] == '\0') {
        return ST_BAD_FIELD;
    }
    memcpy(key, token, key_len);
    key[key_len] = '\0';
    strncpy(value, split + 1, LEX_TOKEN_MAX - 1);
    value[LEX_TOKEN_MAX - 1] = '\0';
    return ST_OK;
}

const char *lex_status_name(StatusCode code) {
    switch (code) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_INT: return "BAD_INT";
        case ST_RANGE: return "RANGE";
        case ST_BAD_ID: return "BAD_ID";
        case ST_BAD_ROLE: return "BAD_ROLE";
        case ST_DUP_ID: return "DUP_ID";
        case ST_FULL: return "FULL";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_SAME_ID: return "SAME_ID";
        case ST_KIA: return "KIA";
        case ST_TARGET_DOWN: return "TARGET_DOWN";
        case ST_UNKNOWN: return "UNKNOWN_CMD";
        case ST_BAD_FIELD: return "BAD_FIELD";
        case ST_BAD_VALUE: return "BAD_VALUE";
        default: return "EMPTY";
    }
}
