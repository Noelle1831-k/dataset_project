#include "common.h"
#include <stdarg.h>

static int id_char(char ch) {
    return isalnum((unsigned char)ch) != 0 || ch == '_' || ch == '-';
}

static void trim_copy(const char *line, char *out, size_t cap) {
    size_t len = strlen(line);
    size_t begin = 0;
    size_t end = len;
    while (begin < end && isspace((unsigned char)line[begin])) {
        begin++;
    }
    while (end > begin && isspace((unsigned char)line[end - 1])) {
        end--;
    }
    size_t span = end - begin;
    if (span >= cap) {
        span = cap - 1;
    }
    memcpy(out, line + begin, span);
    out[span] = '\0';
}

void res_reset(Result *out) {
    out->ok = true;
    out->count = 0;
}

void res_error(Result *out, const char *code) {
    out->ok = false;
    out->count = 0;
    res_line(out, "ERR %s", code);
}

void res_line(Result *out, const char *fmt, ...) {
    if (out->count >= MAX_RESULT_LINES) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(out->lines[out->count], MAX_RESULT_LEN, fmt, args);
    va_end(args);
    out->count++;
}

void lex_tokenize(const char *line, ParsedLine *out) {
    char text[MAX_LINE + 8];
    out->count = 0;
    out->error[0] = '\0';
    out->ok = false;
    trim_copy(line, text, sizeof(text));
    if (text[0] == '\0' || text[0] == '#') {
        out->ok = true;
        return;
    }
    if (strlen(text) > MAX_LINE) {
        snprintf(out->error, sizeof(out->error), "LINE_TOO_LONG");
        return;
    }
    size_t index = 0;
    size_t length = strlen(text);
    while (index < length) {
        while (index < length && isspace((unsigned char)text[index])) {
            index++;
        }
        if (index >= length) {
            break;
        }
        size_t start = index;
        while (index < length && !isspace((unsigned char)text[index])) {
            index++;
        }
        if (out->count >= MAX_TOKENS) {
            snprintf(out->error, sizeof(out->error), "BAD_ARG");
            return;
        }
        size_t span = index - start;
        if (span >= sizeof(out->tokens[0])) {
            span = sizeof(out->tokens[0]) - 1;
        }
        memcpy(out->tokens[out->count], text + start, span);
        out->tokens[out->count][span] = '\0';
        out->count++;
    }
    out->ok = true;
}

void lex_parse_pairs(const ParsedLine *line, Pairs *out) {
    out->count = 0;
    out->ok = false;
    out->error[0] = '\0';
    for (int i = 1; i < line->count; i++) {
        const char *token = line->tokens[i];
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            snprintf(out->error, sizeof(out->error), "BAD_ARG");
            return;
        }
        size_t key_len = (size_t)(equals - token);
        if (key_len >= sizeof(out->items[0].key)) {
            snprintf(out->error, sizeof(out->error), "BAD_ARG");
            return;
        }
        if (out->count >= MAX_PAIRS) {
            snprintf(out->error, sizeof(out->error), "BAD_ARG");
            return;
        }
        Pair *pair = &out->items[out->count];
        for (size_t k = 0; k < key_len; k++) {
            pair->key[k] = (char)tolower((unsigned char)token[k]);
        }
        pair->key[key_len] = '\0';
        for (int prev = 0; prev < out->count; prev++) {
            if (strcmp(out->items[prev].key, pair->key) == 0) {
                snprintf(out->error, sizeof(out->error), "BAD_ARG");
                return;
            }
        }
        snprintf(pair->value, sizeof(pair->value), "%s", equals + 1);
        out->count++;
    }
    out->ok = true;
}

bool lex_decode_int(const char *text, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    const char *body = text;
    bool negative = false;
    if (body[0] == '+' || body[0] == '-') {
        negative = body[0] == '-';
        body++;
    }
    size_t length = strlen(body);
    if (length == 0 || length > 9) {
        return false;
    }
    int64_t value = 0;
    for (size_t i = 0; i < length; i++) {
        if (body[i] < '0' || body[i] > '9') {
            return false;
        }
        value = value * 10 + (body[i] - '0');
    }
    if (value > INT_MAG_LIMIT) {
        return false;
    }
    *out = negative ? -value : value;
    return true;
}

bool lex_valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        if (!id_char(text[i])) {
            return false;
        }
    }
    return true;
}

bool lex_valid_word(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_TOKEN_LEN) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        if (!id_char(text[i])) {
            return false;
        }
    }
    return true;
}

void lex_normalize_id(const char *text, char *out, size_t cap) {
    size_t length = strlen(text);
    if (length >= cap) {
        length = cap - 1;
    }
    for (size_t i = 0; i < length; i++) {
        out[i] = (char)toupper((unsigned char)text[i]);
    }
    out[length] = '\0';
}

void lex_normalize_word(const char *text, char *out, size_t cap) {
    size_t length = strlen(text);
    if (length >= cap) {
        length = cap - 1;
    }
    for (size_t i = 0; i < length; i++) {
        out[i] = (char)tolower((unsigned char)text[i]);
    }
    out[length] = '\0';
}

void lex_command_of(const char *token, char *out, size_t cap) {
    lex_normalize_id(token, out, cap);
}

const char *lex_reject_unknown(const Pairs *pairs, const char *const *allowed, int allowed_count) {
    for (int i = 0; i < pairs->count; i++) {
        bool found = false;
        for (int j = 0; j < allowed_count; j++) {
            if (strcmp(pairs->items[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return "UNKNOWN_FIELD";
        }
    }
    return NULL;
}

const char *lex_pair(const Pairs *pairs, const char *key) {
    for (int i = 0; i < pairs->count; i++) {
        if (strcmp(pairs->items[i].key, key) == 0) {
            return pairs->items[i].value;
        }
    }
    return NULL;
}
