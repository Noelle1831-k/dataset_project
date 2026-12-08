#include "common.h"

static void lex_copy_span(char *out, const char *source, size_t length) {
    if (length >= LEX_TOKEN_SIZE) {
        length = LEX_TOKEN_SIZE - 1;
    }
    memcpy(out, source, length);
    out[length] = '\0';
}

void lex_split(const char *line, Tokens *tokens) {
    size_t pos = 0;
    tokens->count = 0;
    while (line[pos] != '\0' && tokens->count < LEX_MAX_TOKENS) {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        size_t start = pos;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        lex_copy_span(tokens->token[tokens->count], line + start, pos - start);
        tokens->count += 1;
    }
}

bool lex_decode_id(const char *token, char *out) {
    size_t length = strlen(token);
    if (length < 1 || length > DOM_MAX_ID) {
        return false;
    }
    if (token[0] < 'a' || token[0] > 'z') {
        return false;
    }
    for (size_t idx = 1; idx < length; idx += 1) {
        char ch = token[idx];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    strcpy(out, token);
    return true;
}

bool lex_decode_style(const char *token, char *out) {
    static const char *names[] = {"dots", "stripes", "grid", "waves", "chevron"};
    for (int idx = 0; idx < 5; idx += 1) {
        if (strcmp(token, names[idx]) == 0) {
            strcpy(out, token);
            return true;
        }
    }
    return false;
}

bool lex_decode_shape(const char *token, char *out) {
    static const char *names[] = {"circle", "square", "triangle", "star"};
    for (int idx = 0; idx < 4; idx += 1) {
        if (strcmp(token, names[idx]) == 0) {
            strcpy(out, token);
            return true;
        }
    }
    return false;
}

bool lex_decode_color(const char *token, char *out) {
    if (strlen(token) != DOM_MAX_COLOR) {
        return false;
    }
    for (int idx = 0; idx < DOM_MAX_COLOR; idx += 1) {
        if (!isxdigit((unsigned char)token[idx])) {
            return false;
        }
        out[idx] = (char)toupper((unsigned char)token[idx]);
    }
    out[DOM_MAX_COLOR] = '\0';
    return true;
}

StatusCode lex_parse_int(const char *token, int low, int high, int *out) {
    size_t length = strlen(token);
    if (length < 1) {
        return ST_BAD_INT;
    }
    for (size_t idx = 0; idx < length; idx += 1) {
        if (token[idx] < '0' || token[idx] > '9') {
            return ST_BAD_INT;
        }
    }
    if (length > 9) {
        return ST_RANGE;
    }
    int64_t value = 0;
    for (size_t idx = 0; idx < length; idx += 1) {
        value = value * 10 + (token[idx] - '0');
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = (int)value;
    return ST_OK;
}
