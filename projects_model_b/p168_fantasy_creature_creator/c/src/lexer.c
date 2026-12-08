#include "common.h"

const char *err_name(ErrCode code) {
    switch (code) {
    case ERR_SYNTAX:
        return "SYNTAX";
    case ERR_ARG:
        return "ARG";
    case ERR_RANGE:
        return "RANGE";
    case ERR_DUP:
        return "DUP";
    case ERR_FULL:
        return "FULL";
    case ERR_NOTFOUND:
        return "NOTFOUND";
    case ERR_ROLLBACK:
        return "ROLLBACK";
    default:
        return "ARG";
    }
}

const char *lex_text(const ParsedLine *line, const char *key) {
    int index = 0;
    while (index < line->count) {
        if (strcmp(line->fields[index].key, key) == 0) {
            return line->fields[index].value;
        }
        index += 1;
    }
    return NULL;
}

ErrCode lex_parse_line(const char *raw, ParsedLine *out) {
    char work[LINE_BUFFER];
    size_t length = strlen(raw);
    size_t pos = 0;
    int token_index = 0;
    if (length >= sizeof(work)) {
        return ERR_SYNTAX;
    }
    memcpy(work, raw, length + 1);
    while (length > 0 && isspace((unsigned char)work[length - 1]) != 0) {
        work[--length] = '\0';
    }
    while (pos < length && isspace((unsigned char)work[pos]) != 0) {
        pos += 1;
    }
    if (pos == length) {
        return ERR_SYNTAX;
    }
    out->count = 0;
    while (pos < length) {
        size_t start = pos;
        size_t token_len = 0;
        char token[MAX_TOKEN_LEN];
        while (pos < length && isspace((unsigned char)work[pos]) == 0) {
            pos += 1;
        }
        token_len = pos - start;
        if (token_len == 0 || token_len >= MAX_TOKEN_LEN) {
            return ERR_SYNTAX;
        }
        memcpy(token, work + start, token_len);
        token[token_len] = '\0';
        if (token_index == 0) {
            size_t index = 0;
            while (index < token_len) {
                out->verb[index] = (char)toupper((unsigned char)token[index]);
                index += 1;
            }
            out->verb[token_len] = '\0';
        } else {
            char *eq = strchr(token, '=');
            char *key = token;
            char *value = NULL;
            int scan = 0;
            if (eq == NULL) {
                return ERR_SYNTAX;
            }
            *eq = '\0';
            value = eq + 1;
            if (*key == '\0' || *value == '\0' || out->count >= MAX_TOKENS) {
                return ERR_SYNTAX;
            }
            while (scan < out->count) {
                if (strcmp(out->fields[scan].key, key) == 0) {
                    return ERR_SYNTAX;
                }
                scan += 1;
            }
            strcpy(out->fields[out->count].key, key);
            strcpy(out->fields[out->count].value, value);
            out->count += 1;
        }
        token_index += 1;
        while (pos < length && isspace((unsigned char)work[pos]) != 0) {
            pos += 1;
        }
    }
    if (token_index == 0) {
        return ERR_SYNTAX;
    }
    return ERR_NONE;
}

static ErrCode lex_decode_int(const char *text, int64_t *out) {
    size_t length = strlen(text);
    size_t pos = 0;
    bool negative = false;
    int64_t magnitude = 0;
    if (length == 0) {
        return ERR_ARG;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        pos = 1;
    }
    if (pos >= length || length - pos > 18) {
        return ERR_ARG;
    }
    while (pos < length) {
        if (isdigit((unsigned char)text[pos]) == 0) {
            return ERR_ARG;
        }
        magnitude = magnitude * 10 + (int64_t)(text[pos] - '0');
        pos += 1;
    }
    *out = negative ? -magnitude : magnitude;
    return ERR_NONE;
}

ErrCode lex_demand_int(const ParsedLine *line, const char *key, int64_t low,
                       int64_t high, int64_t *out) {
    const char *text = lex_text(line, key);
    int64_t value = 0;
    ErrCode code = ERR_NONE;
    if (text == NULL) {
        return ERR_ARG;
    }
    code = lex_decode_int(text, &value);
    if (code != ERR_NONE) {
        return code;
    }
    if (value < low || value > high) {
        return ERR_RANGE;
    }
    *out = value;
    return ERR_NONE;
}

ErrCode lex_opt_int(const ParsedLine *line, const char *key, int64_t low,
                    int64_t high, bool *present, int64_t *out) {
    const char *text = lex_text(line, key);
    int64_t value = 0;
    ErrCode code = ERR_NONE;
    if (text == NULL) {
        *present = false;
        return ERR_NONE;
    }
    code = lex_decode_int(text, &value);
    if (code != ERR_NONE) {
        return code;
    }
    if (value < low || value > high) {
        return ERR_RANGE;
    }
    *present = true;
    *out = value;
    return ERR_NONE;
}

ErrCode lex_demand_text(const ParsedLine *line, const char *key, const char **out) {
    const char *text = lex_text(line, key);
    if (text == NULL || strlen(text) > MAX_TEXT_LEN) {
        return ERR_ARG;
    }
    *out = text;
    return ERR_NONE;
}

ErrCode lex_opt_text(const ParsedLine *line, const char *key, const char **out) {
    const char *text = lex_text(line, key);
    if (text == NULL) {
        return ERR_NONE;
    }
    if (strlen(text) > MAX_TEXT_LEN) {
        return ERR_ARG;
    }
    *out = text;
    return ERR_NONE;
}

bool lex_token_ok(const char *value) {
    size_t index = 0;
    if (value == NULL || value[0] == '\0') {
        return false;
    }
    while (value[index] != '\0') {
        char ch = value[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
        index += 1;
    }
    return true;
}

ErrCode lex_require_keys(const ParsedLine *line, const char *const *allowed,
                         int allowed_count) {
    int index = 0;
    while (index < line->count) {
        int scan = 0;
        bool found = false;
        while (scan < allowed_count) {
            if (strcmp(line->fields[index].key, allowed[scan]) == 0) {
                found = true;
                break;
            }
            scan += 1;
        }
        if (!found) {
            return ERR_SYNTAX;
        }
        index += 1;
    }
    return ERR_NONE;
}
