#include "common.h"
int lex_split(char *line, char **tokens, int maximum) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < maximum) {
        tokens[count++] = token;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}
int lex_command(const char *text, char *out) {
    size_t length = strlen(text);
    if (length < 1 || length > 12) return 0;
    for (size_t i = 0; i < length; ++i) {
        if (!isalpha((unsigned char)text[i])) return 0;
        out[i] = (char)toupper((unsigned char)text[i]);
    }
    out[length] = '\0';
    return 1;
}
int lex_id(const char *text, char *out) {
    size_t length = strlen(text);
    if (length < 1 || length > FIELD_MAX) return 0;
    for (size_t i = 0; i < length; ++i) {
        char ch = text[i];
        if (!isalnum((unsigned char)ch) && ch != '-' && ch != '_') return 0;
    }
    memcpy(out, text, length + 1);
    return 1;
}
int lex_word(const char *text, char *out) {
    size_t length = strlen(text);
    if (length < 1 || length > FIELD_MAX) return 0;
    for (size_t i = 0; i < length; ++i) {
        if (!isalpha((unsigned char)text[i])) return 0;
        out[i] = (char)tolower((unsigned char)text[i]);
    }
    out[length] = '\0';
    return 1;
}
int lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (*text == '\0') return 0;
    int64_t value = 0;
    for (size_t i = 0; text[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)text[i])) return 0;
        int64_t digit = text[i] - '0';
        if (value > (high - digit) / 10) return 0;
        value = value * 10 + digit;
    }
    if (value < low || value > high) return 0;
    *out = value;
    return 1;
}
