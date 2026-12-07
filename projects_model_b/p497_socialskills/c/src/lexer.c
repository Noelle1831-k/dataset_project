#include "common.h"

static char upper_char(char ch) {
    return (char)toupper((unsigned char)ch);
}

int lex_split(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        size_t skip = strspn(cursor, " \t\r\n");
        cursor += skip;
        if (*cursor == '\0') break;
        if (count >= max_tokens) return max_tokens + 1;
        tokens[count] = cursor;
        count += 1;
        size_t span = strcspn(cursor, " \t\r\n");
        cursor += span;
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

void lex_command(char *const tokens[], int count, char out[16]) {
    if (count <= 0) {
        out[0] = '\0';
        return;
    }
    size_t length = strlen(tokens[0]);
    if (length >= 16) length = 15;
    for (size_t index = 0; index < length; ++index) out[index] = upper_char(tokens[0][index]);
    out[length] = '\0';
}

bool lex_expected(int count, int wanted) {
    return count == wanted;
}

bool lex_parse_i64(const char *token, int64_t low, int64_t high, int64_t *value) {
    if (token == NULL || token[0] == '\0') return false;
    size_t start = token[0] == '-' ? 1 : 0;
    if (token[start] == '\0') return false;
    int64_t decoded = 0;
    for (size_t index = start; token[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)token[index])) return false;
        decoded = decoded * 10 + (token[index] - '0');
        if (decoded > 100000000LL) return false;
    }
    if (start == 1) decoded = -decoded;
    if (decoded < low || decoded > high) return false;
    *value = decoded;
    return true;
}

bool lex_parse_word(const char *token) {
    if (token == NULL) return false;
    size_t length = strlen(token);
    if (length == 0 || length > 32) return false;
    for (size_t index = 0; index < length; ++index) {
        if (!isalnum((unsigned char)token[index]) && token[index] != '_' && token[index] != '-') return false;
    }
    return true;
}

bool lex_parse_skill(const char *token, char out[16]) {
    size_t length = strlen(token);
    if (length == 0 || length >= 16) return false;
    for (size_t index = 0; index < length; ++index) out[index] = upper_char(token[index]);
    out[length] = '\0';
    return strcmp(out, "COMMUNICATION") == 0 || strcmp(out, "EMPATHY") == 0 ||
           strcmp(out, "LISTENING") == 0 || strcmp(out, "RESILIENCE") == 0;
}

bool lex_parse_track(const char *token, char out[16]) {
    size_t length = strlen(token);
    if (length == 0 || length >= 16) return false;
    for (size_t index = 0; index < length; ++index) out[index] = upper_char(token[index]);
    out[length] = '\0';
    return strcmp(out, "CAREER") == 0 || strcmp(out, "FRIENDS") == 0 || strcmp(out, "FAMILY") == 0;
}
