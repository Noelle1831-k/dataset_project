#include "common.h"

const char *st_name(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUP: return "DUP";
        case ST_RANGE: return "RANGE";
        case ST_SYNTAX: return "SYNTAX";
        default: return "SYNTAX";
    }
}

static bool lex_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

static bool lex_letter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool lex_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool lex_word_char(char ch) {
    return lex_letter(ch) || lex_digit(ch);
}

static bool lex_id_char(char ch) {
    return lex_word_char(ch) || ch == '_' || ch == '.' || ch == ':' || ch == '-';
}

void lex_upper(const char *source, char *out, size_t capacity) {
    size_t index = 0;
    if (capacity == 0) {
        return;
    }
    while (source[index] != '\0' && index + 1 < capacity) {
        char ch = source[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        out[index] = ch;
        ++index;
    }
    out[index] = '\0';
}

StatusCode lex_parse(const char *line, ParsedLine *out) {
    size_t pos = 0;
    char token[VALUE_CAP];
    size_t used;
    memset(out, 0, sizeof(*out));
    while (lex_space(line[pos])) {
        ++pos;
    }
    if (line[pos] == '\0') {
        out->blank = true;
        return ST_OK;
    }
    used = 0;
    while (line[pos] != '\0' && !lex_space(line[pos])) {
        if (used + 1 >= KEY_CAP) {
            return ST_SYNTAX;
        }
        token[used++] = line[pos++];
    }
    token[used] = '\0';
    if (!lex_letter(token[0])) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; index < used; ++index) {
        if (!lex_word_char(token[index])) {
            return ST_SYNTAX;
        }
    }
    lex_upper(token, out->verb, sizeof(out->verb));
    while (true) {
        while (lex_space(line[pos])) {
            ++pos;
        }
        if (line[pos] == '\0') {
            break;
        }
        used = 0;
        while (line[pos] != '\0' && !lex_space(line[pos])) {
            if (used + 1 >= VALUE_CAP) {
                return ST_BAD_ARG;
            }
            token[used++] = line[pos++];
        }
        token[used] = '\0';
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        *equals = '\0';
        if (out->nparams >= PARAM_CAP) {
            return ST_BAD_ARG;
        }
        Param *param = &out->params[out->nparams];
        if (strlen(token) + 1 > KEY_CAP) {
            return ST_BAD_ARG;
        }
        for (size_t index = 0; token[index] != '\0'; ++index) {
            char ch = token[index];
            if (ch >= 'A' && ch <= 'Z') {
                ch = (char)(ch - 'A' + 'a');
            }
            param->key[index] = ch;
        }
        param->key[strlen(token)] = '\0';
        if (strlen(equals + 1) + 1 > VALUE_CAP) {
            return ST_BAD_ARG;
        }
        memcpy(param->value, equals + 1, strlen(equals + 1) + 1);
        for (size_t index = 0; index < out->nparams; ++index) {
            if (strcmp(out->params[index].key, param->key) == 0) {
                return ST_SYNTAX;
            }
        }
        out->nparams += 1;
    }
    return ST_OK;
}

StatusCode lex_ensure(const ParsedLine *line, const char *const *allowed,
                      size_t count) {
    for (size_t index = 0; index < line->nparams; ++index) {
        bool found = false;
        for (size_t allow = 0; allow < count; ++allow) {
            if (strcmp(line->params[index].key, allowed[allow]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

static const char *lex_value(const ParsedLine *line, const char *key) {
    for (size_t index = 0; index < line->nparams; ++index) {
        if (strcmp(line->params[index].key, key) == 0) {
            return line->params[index].value;
        }
    }
    return NULL;
}

StatusCode lex_int(const ParsedLine *line, const char *key, int64_t fallback,
                   bool required, int64_t low, int64_t high, int64_t *out) {
    const char *text = lex_value(line, key);
    if (text == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    size_t pos = 0;
    if (text[pos] == '+' || text[pos] == '-') {
        ++pos;
    }
    if (text[pos] == '\0') {
        return ST_BAD_ARG;
    }
    for (size_t index = pos; text[index] != '\0'; ++index) {
        if (!lex_digit(text[index])) {
            return ST_BAD_ARG;
        }
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return ST_RANGE;
    }
    if (parsed < low || parsed > high) {
        return ST_RANGE;
    }
    *out = (int64_t)parsed;
    return ST_OK;
}

StatusCode lex_id(const ParsedLine *line, const char *key, char *out,
                  size_t capacity) {
    const char *text = lex_value(line, key);
    if (text == NULL || text[0] == '\0' || strlen(text) + 1 > capacity) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; text[index] != '\0'; ++index) {
        if (!lex_id_char(text[index])) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, strlen(text) + 1);
    return ST_OK;
}

StatusCode lex_name(const ParsedLine *line, char *out, size_t capacity) {
    return lex_id(line, "name", out, capacity);
}
