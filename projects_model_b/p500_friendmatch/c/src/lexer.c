#include "common.h"
static int copy_token(char *dst, size_t cap, const char *src) {
    size_t size = strlen(src);
    if (size == 0 || size >= cap) return 0;
    memcpy(dst, src, size + 1);
    return 1;
}
int lex_tokenize(const char *line, TokenList *out) {
    out->count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) index++;
        if (line[index] == '\0') break;
        char token[FM_MAX_TOKEN];
        int length = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (length >= FM_MAX_TOKEN - 1) return 0;
            token[length++] = line[index++];
        }
        token[length] = '\0';
        if (out->count >= FM_MAX_TOKENS) return 0;
        memcpy(out->tokens[out->count], token, (size_t)length + 1);
        out->count++;
    }
    return 1;
}
int lex_word(const char *text, char *out, size_t cap) {
    size_t size = strlen(text);
    if (size < 2 || size > 12 || size >= cap) return 0;
    for (size_t index = 0; index < size; index++) {
        unsigned char ch = (unsigned char)tolower((unsigned char)text[index]);
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '-')) return 0;
        out[index] = (char)ch;
    }
    out[size] = '\0';
    return 1;
}
int lex_id(const char *text, char *out, size_t cap) {
    size_t size = strlen(text);
    if (size < 2 || size > 12 || size >= cap) return 0;
    for (size_t index = 0; index < size; index++) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '_') return 0;
    }
    return copy_token(out, cap, text);
}
int lex_int(const char *text, int low, int high, int *out) {
    size_t size = strlen(text);
    if (size == 0 || size > 6) return 0;
    int value = 0;
    for (size_t index = 0; index < size; index++) {
        if (!isdigit((unsigned char)text[index])) return 0;
        value = value * 10 + (text[index] - '0');
    }
    if (value < low || value > high) return 0;
    *out = value;
    return 1;
}
int lex_interests(const char *text, StringList *out) {
    out->count = 0;
    size_t start = 0;
    size_t end = 0;
    size_t size = strlen(text);
    while (start <= size) {
        while (end < size && text[end] != ',') end++;
        char part[FM_MAX_WORD];
        if (end - start >= sizeof(part)) return 0;
        memcpy(part, text + start, end - start);
        part[end - start] = '\0';
        if (out->count >= FM_MAX_INTERESTS) return 0;
        if (!lex_word(part, out->items[out->count], FM_MAX_WORD)) return 0;
        for (int prior = 0; prior < out->count; prior++) {
            if (strcmp(out->items[prior], out->items[out->count]) == 0) return 0;
        }
        out->count++;
        if (end == size) break;
        start = ++end;
    }
    return out->count >= 1 && out->count <= FM_MAX_INTERESTS;
}
