#include "common.h"

bool lex_clean_line(const char *raw, char out[], size_t cap) {
    size_t begin = 0;
    size_t end = strlen(raw);
    while (begin < end && isspace((unsigned char)raw[begin])) {
        ++begin;
    }
    while (end > begin && isspace((unsigned char)raw[end - 1])) {
        --end;
    }
    if (begin == end || raw[begin] == '#' || end - begin >= cap) {
        return false;
    }
    size_t length = end - begin;
    memcpy(out, raw + begin, length);
    out[length] = '\0';
    return true;
}

void lex_split(const char *text, TokenLine *line) {
    size_t index = 0;
    line->count = 0;
    while (text[index] != '\0') {
        while (text[index] != '\0' && isspace((unsigned char)text[index])) {
            ++index;
        }
        if (text[index] == '\0') {
            break;
        }
        size_t length = 0;
        int slot = line->count;
        while (text[index] != '\0' && !isspace((unsigned char)text[index])) {
            if (slot < TOKENS_MAX && length < TOKEN_MAX) {
                line->tokens[slot][length] = text[index];
            }
            ++length;
            ++index;
        }
        if (slot < TOKENS_MAX) {
            size_t stored = length < TOKEN_MAX ? length : TOKEN_MAX;
            line->tokens[slot][stored] = '\0';
        }
        ++line->count;
    }
}

bool lex_decode_int(const char *token, int64_t *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (token[pos] == '+' || token[pos] == '-') {
        negative = token[pos] == '-';
        ++pos;
    }
    size_t digits = strlen(token) - pos;
    if (digits == 0 || digits > 12) {
        return false;
    }
    int64_t number = 0;
    while (token[pos] != '\0') {
        if (token[pos] < '0' || token[pos] > '9') {
            return false;
        }
        number = number * 10 + (token[pos] - '0');
        ++pos;
    }
    *value = negative ? -number : number;
    return true;
}

bool lex_decode_range(const char *token, int64_t low, int64_t high, int64_t *value) {
    int64_t decoded = 0;
    if (!lex_decode_int(token, &decoded) || decoded < low || decoded > high) {
        return false;
    }
    *value = decoded;
    return true;
}

bool lex_valid_id(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length < 1 || length > ID_MAX) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = token[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_valid_category(const char *token) {
    return strcmp(token, "WARM") == 0 || strcmp(token, "COOL") == 0
        || strcmp(token, "MONO") == 0 || strcmp(token, "VIVID") == 0;
}

void lex_copy_token(char dest[ID_MAX + 1], const char *source) {
    size_t length = strlen(source);
    if (length > ID_MAX) {
        length = ID_MAX;
    }
    memcpy(dest, source, length);
    dest[length] = '\0';
}
