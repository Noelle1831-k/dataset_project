#include "common.h"

static bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool is_name_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
           is_digit_char(ch) || ch == '_' || ch == '-';
}

static char lower_char(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return (char)(ch - 'A' + 'a');
    }
    return ch;
}

const char *lex_code_text(LexCode code) {
    switch (code) {
    case LEX_SYNTAX:
        return "SYNTAX";
    case LEX_ARG:
        return "ARG";
    case LEX_RANGE:
        return "RANGE";
    case LEX_UNKNOWN:
        return "UNKNOWN";
    case LEX_DUP:
        return "DUP";
    case LEX_EMPTY:
        return "EMPTY";
    default:
        return "SYNTAX";
    }
}

void lex_upper_copy(const char *src, char *dst, size_t cap) {
    size_t index = 0;
    while (src[index] != '\0' && index + 1 < cap) {
        char ch = src[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dst[index] = ch;
        index += 1;
    }
    dst[index] = '\0';
}

int lex_tokenize(const char *line, char tokens[][P236_MAX_TOKEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return count;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 < P236_MAX_TOKEN) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

LexCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return LEX_SYNTAX;
    }
    size_t length = strlen(text);
    size_t pos = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        pos = 1;
    }
    if (pos == length || length - pos > 12) {
        return LEX_SYNTAX;
    }
    int64_t value = 0;
    for (size_t index = pos; index < length; ++index) {
        if (!is_digit_char(text[index])) {
            return LEX_SYNTAX;
        }
        value = value * 10 + (text[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return LEX_RANGE;
    }
    *out = value;
    return LEX_OK;
}

LexCode lex_parse_name(const char *text, char out[P236_MAX_NAME]) {
    size_t length = strlen(text);
    if (length < 1 || length >= P236_MAX_NAME) {
        return LEX_SYNTAX;
    }
    for (size_t index = 0; index < length; ++index) {
        if (!is_name_char(text[index])) {
            return LEX_SYNTAX;
        }
    }
    memcpy(out, text, length + 1);
    return LEX_OK;
}

LexCode lex_parse_keyword(const char *text, const char *const *allowed, int nallowed,
                          char *out, size_t cap) {
    size_t length = strlen(text);
    if (length + 1 > cap) {
        return LEX_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        out[index] = lower_char(text[index]);
    }
    out[length] = '\0';
    for (int index = 0; index < nallowed; ++index) {
        if (strcmp(out, allowed[index]) == 0) {
            return LEX_OK;
        }
    }
    return LEX_ARG;
}

bool lex_has_option(const Options *opts, const char *key) {
    for (int index = 0; index < opts->n; ++index) {
        if (strcmp(opts->keys[index], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_option_value(const Options *opts, const char *key) {
    for (int index = 0; index < opts->n; ++index) {
        if (strcmp(opts->keys[index], key) == 0) {
            return opts->vals[index];
        }
    }
    return "";
}

LexCode lex_split_options(char tokens[][P236_MAX_TOKEN], int ntokens,
                          const char *const *allowed, int nallowed, Options *opts) {
    opts->n = 0;
    for (int index = 0; index < ntokens; ++index) {
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            return LEX_SYNTAX;
        }
        *equals = '\0';
        const char *raw = equals + 1;
        char key[P236_MAX_TOKEN];
        if (raw[0] == '\0') {
            return LEX_ARG;
        }
        if (lex_parse_keyword(tokens[index], allowed, nallowed, key, sizeof(key)) != LEX_OK) {
            return LEX_ARG;
        }
        if (lex_has_option(opts, key)) {
            return LEX_DUP;
        }
        if (opts->n >= P236_MAX_OPTIONS) {
            return LEX_ARG;
        }
        snprintf(opts->keys[opts->n], P236_MAX_TOKEN, "%s", key);
        snprintf(opts->vals[opts->n], P236_MAX_TOKEN, "%s", raw);
        opts->n += 1;
    }
    return LEX_OK;
}
