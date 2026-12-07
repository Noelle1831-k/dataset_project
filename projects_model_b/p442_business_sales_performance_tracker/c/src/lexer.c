#include "common.h"

void lex_tokenize(const char *line, Tokenized *out) {
    size_t start = 0;
    size_t end = strlen(line);
    size_t index = 0;
    out->valid = 1;
    out->count = 0;
    while (start < end && isspace((unsigned char)line[start])) start += 1;
    while (end > start && isspace((unsigned char)line[end - 1])) end -= 1;
    for (index = start; index < end; index += 1) {
        if (iscntrl((unsigned char)line[index])) out->valid = 0;
    }
    index = start;
    while (index < end) {
        size_t length = 0;
        if (line[index] == ' ') { index += 1; continue; }
        if (out->count >= WORDS_MAX) { out->valid = 0; return; }
        while (index < end && line[index] != ' ') {
            if (length + 1 >= WORD_CAP) { out->valid = 0; return; }
            out->words[out->count][length++] = line[index++];
        }
        out->words[out->count][length] = '\0';
        out->count += 1;
    }
}

StatusCode lex_integer(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t index;
    int64_t value = 0;
    size_t length = strlen(text);
    if (length == 0 || length > 10) return ST_BAD_ARG;
    for (index = 0; index < length; index += 1) {
        if (!isdigit((unsigned char)text[index])) return ST_BAD_ARG;
        value = value * 10 + (text[index] - '0');
    }
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_ident(const char *text, size_t limit, char *out) {
    size_t index;
    size_t length = strlen(text);
    if (length == 0 || length > limit) return ST_BAD_ARG;
    for (index = 0; index < length; index += 1) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') return ST_BAD_ARG;
        out[index] = (char)toupper((unsigned char)ch);
    }
    out[length] = '\0';
    return ST_OK;
}

StatusCode lex_status(const char *text, char *out) {
    size_t index;
    size_t length = strlen(text);
    if (length == 0 || length >= WORD_CAP) return ST_BAD_ARG;
    for (index = 0; index <= length; index += 1) out[index] = (char)toupper((unsigned char)text[index]);
    if (strcmp(out, "OPEN") == 0 || strcmp(out, "CLOSED") == 0 || strcmp(out, "ANY") == 0)
        return ST_OK;
    return ST_BAD_ARG;
}

StatusCode lex_options(const Tokenized *tokens, const char *allowed[], size_t allowed_count,
                       LexOptions *out) {
    int t;
    out->count = 0;
    for (t = 1; t < tokens->count; t += 1) {
        const char *text = tokens->words[t];
        const char *equals = strchr(text, '=');
        char key[16];
        size_t key_len, index, a;
        if (equals == NULL || equals == text || equals[1] == '\0') return ST_BAD_ARG;
        key_len = (size_t)(equals - text);
        if (key_len >= sizeof(key)) return ST_BAD_ARG;
        memcpy(key, text, key_len);
        key[key_len] = '\0';
        for (a = 0; a < allowed_count; a += 1) if (strcmp(key, allowed[a]) == 0) break;
        if (a == allowed_count || out->count >= OPTIONS_MAX) return ST_BAD_ARG;
        for (index = 0; index < (size_t)out->count; index += 1)
            if (strcmp(out->items[index].key, key) == 0) return ST_BAD_ARG;
        strcpy(out->items[out->count].key, key);
        strncpy(out->items[out->count].value, equals + 1, WORD_CAP - 1);
        out->items[out->count].value[WORD_CAP - 1] = '\0';
        out->count += 1;
    }
    return ST_OK;
}

const char *lex_option(const LexOptions *options, const char *key) {
    int index;
    for (index = 0; index < options->count; index += 1)
        if (strcmp(options->items[index].key, key) == 0) return options->items[index].value;
    return NULL;
}
