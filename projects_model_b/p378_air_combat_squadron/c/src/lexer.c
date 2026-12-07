#include "common.h"

int lex_split(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < max_tokens) {
        tokens[count++] = token;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

int lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0' || text[0] == '+') return 0;
    size_t index = text[0] == '-' ? 1 : 0;
    if (text[index] == '\0') return 0;
    int negative = text[0] == '-';
    int64_t value = 0;
    for (; text[index] != '\0'; index++) {
        if (!isdigit((unsigned char)text[index])) return 0;
        int digit = text[index] - '0';
        if (value > (INT64_MAX - digit) / 10) return 0;
        value = value * 10 + digit;
    }
    if (negative) value = -value;
    *out = value;
    return value >= low && value <= high;
}

int lex_name(const char *text, char out[NAME_LEN], int upper) {
    size_t index = 0;
    if (text == NULL) return 0;
    while (text[index] != '\0' && index + 1 < NAME_LEN) {
        unsigned char ch = (unsigned char)text[index];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) return 0;
        out[index] = upper ? (char)toupper(ch) : (char)ch;
        index++;
    }
    if (text[index] != '\0' || index == 0) return 0;
    out[index] = '\0';
    return 1;
}

int lex_ident(const char *text, char out[NAME_LEN]) {
    if (text == NULL || strlen(text) > 8) return 0;
    return lex_name(text, out, 1);
}

int lex_role(const char *text, char out[NAME_LEN]) {
    if (!lex_name(text, out, 1)) return 0;
    return strcmp(out, "FIGHTER") == 0 || strcmp(out, "INTERCEPTOR") == 0
        || strcmp(out, "BOMBER") == 0;
}

int lex_status(const char *text, char out[NAME_LEN]) {
    if (!lex_name(text, out, 1)) return 0;
    return strcmp(out, "ACTIVE") == 0 || strcmp(out, "DAMAGED") == 0
        || strcmp(out, "DOWN") == 0;
}

int lex_filter_pair(const char *token, char key[NAME_LEN], char val[NAME_LEN]) {
    const char *mark = strchr(token, '=');
    if (mark == NULL || strchr(mark + 1, '=') != NULL) return 0;
    size_t key_len = (size_t)(mark - token);
    if (key_len == 0 || key_len >= NAME_LEN) return 0;
    const char *value = mark + 1;
    if (*value == '\0' || strlen(value) >= NAME_LEN) return 0;
    memcpy(key, token, key_len);
    key[key_len] = '\0';
    strcpy(val, value);
    return 1;
}
