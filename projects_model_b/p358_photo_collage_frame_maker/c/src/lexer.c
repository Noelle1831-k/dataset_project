#include "common.h"

int lex_split(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor == '\0') break;
        if (count < max_tokens) tokens[count] = cursor;
        ++count;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor != '\0') *cursor++ = '\0';
    }
    return count > max_tokens ? max_tokens : count;
}

bool lex_valid_id(const char *id) {
    size_t len = strlen(id);
    if (len < 1 || len > 16) return false;
    for (size_t i = 0; i < len; ++i) {
        if (!isalnum((unsigned char)id[i]) && id[i] != '_' && id[i] != '-') return false;
    }
    return true;
}

bool lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *value) {
    if (token == NULL || *token == '\0') return false;
    size_t pos = 0;
    bool negative = false;
    if (token[pos] == '+' || token[pos] == '-') {
        negative = token[pos] == '-';
        ++pos;
    }
    if (token[pos] == '\0') return false;
    int64_t magnitude = 0;
    for (; token[pos] != '\0'; ++pos) {
        if (!isdigit((unsigned char)token[pos])) return false;
        int digit = token[pos] - '0';
        if (magnitude > (INT64_MAX - digit) / 10) return false;
        magnitude = magnitude * 10 + digit;
    }
    int64_t candidate = negative ? -magnitude : magnitude;
    if (candidate < low || candidate > high) return false;
    *value = candidate;
    return true;
}

bool lex_field(char *token, char **key, char **value) {
    char *equals = strchr(token, '=');
    if (equals == NULL || equals == token || equals[1] == '\0') return false;
    *equals = '\0';
    *key = token;
    *value = equals + 1;
    for (char *p = *key; *p != '\0'; ++p) *p = (char)tolower((unsigned char)*p);
    return true;
}

bool lex_frame(const char *token, Frame *frame) {
    char upper[8];
    size_t i = 0;
    for (; token[i] != '\0' && i < sizeof(upper) - 1; ++i) {
        upper[i] = (char)toupper((unsigned char)token[i]);
    }
    if (token[i] != '\0') return false;
    upper[i] = '\0';
    if (strcmp(upper, "NONE") == 0) *frame = FR_NONE;
    else if (strcmp(upper, "OAK") == 0) *frame = FR_OAK;
    else if (strcmp(upper, "GOLD") == 0) *frame = FR_GOLD;
    else if (strcmp(upper, "FILM") == 0) *frame = FR_FILM;
    else if (strcmp(upper, "LINEN") == 0) *frame = FR_LINEN;
    else return false;
    return true;
}

const char *frame_name(Frame frame) {
    static const char *names[] = {"NONE", "OAK", "GOLD", "FILM", "LINEN"};
    return (frame >= FR_NONE && frame <= FR_LINEN) ? names[frame] : "NONE";
}
