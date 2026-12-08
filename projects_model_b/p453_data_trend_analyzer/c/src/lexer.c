#include "common.h"

static bool name_char(char ch) {
    unsigned char value = (unsigned char)ch;
    return isalnum(value) || ch == '_' || ch == '-' || ch == '.' || ch == ':';
}

static bool label_char(char ch) {
    return name_char(ch) || ch == '/' || ch == '+';
}

static bool known_command(const char *text) {
    return strcmp(text, "REGISTER") == 0 || strcmp(text, "APPEND") == 0
        || strcmp(text, "REMOVE") == 0 || strcmp(text, "TREND") == 0
        || strcmp(text, "RANK") == 0 || strcmp(text, "REPORT") == 0
        || strcmp(text, "ROLLBACK") == 0 || strcmp(text, "EXIT") == 0
        || strcmp(text, "QUIT") == 0;
}

static void command_bounds(const char *text, int *low, int *high) {
    *low = 1;
    *high = 1;
    if (strcmp(text, "REGISTER") == 0) { *low = 3; *high = 3; }
    if (strcmp(text, "APPEND") == 0) { *low = 4; *high = 4; }
    if (strcmp(text, "REMOVE") == 0 || strcmp(text, "TREND") == 0
        || strcmp(text, "RANK") == 0) { *low = 2; *high = 3; }
    if (strcmp(text, "REPORT") == 0 || strcmp(text, "ROLLBACK") == 0) {
        *low = 2; *high = 2;
    }
}

void lex_split(const char *line, Tokens *out) {
    out->valid = true;
    out->empty = false;
    out->count = 0;
    const char *start = line;
    while (*start != '\0' && isspace((unsigned char)*start)) { start += 1; }
    const char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) { end -= 1; }
    if (start == end) { out->empty = true; return; }
    const char *cursor = start;
    while (cursor < end) {
        while (cursor < end && isspace((unsigned char)*cursor)) { cursor += 1; }
        if (cursor >= end) { break; }
        if (out->count >= MAX_TOKENS) { out->valid = false; return; }
        const char *word_start = cursor;
        while (cursor < end && !isspace((unsigned char)*cursor)) { cursor += 1; }
        int length = (int)(cursor - word_start);
        if (length <= 0 || length >= TOKEN_SIZE) { out->valid = false; return; }
        memcpy(out->words[out->count], word_start, (size_t)length);
        out->words[out->count][length] = '\0';
        out->count += 1;
    }
    for (int index = 0; out->words[0][index] != '\0'; index += 1) {
        out->words[0][index] = (char)toupper((unsigned char)out->words[0][index]);
    }
}

bool lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') { return false; }
    int index = 0;
    bool negative = false;
    if (text[0] == '-') { negative = true; index = 1; }
    if (text[index] == '\0') { return false; }
    if (text[index] == '0' && text[index + 1] != '\0') { return false; }
    if (negative && strcmp(text, "-0") == 0) { return false; }
    int64_t value = 0;
    for (; text[index] != '\0'; index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') { return false; }
        int64_t digit = (int64_t)(ch - '0');
        if (value > (high + 9) / 10) { return false; }
        value = value * 10 + digit;
    }
    if (negative) { value = -value; }
    if (value < low || value > high) { return false; }
    *out = value;
    return true;
}

bool lex_valid_name(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID) { return false; }
    for (size_t index = 0; index < length; index += 1) {
        if (!name_char(text[index])) { return false; }
    }
    return true;
}

bool lex_valid_label(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_LABEL) { return false; }
    for (size_t index = 0; index < length; index += 1) {
        if (!label_char(text[index])) { return false; }
    }
    return true;
}

const char *lex_shape_error(const Tokens *tokens) {
    if (tokens->empty) { return ""; }
    if (!known_command(tokens->words[0])) { return "ERR CMD"; }
    int low = 1;
    int high = 1;
    command_bounds(tokens->words[0], &low, &high);
    if (tokens->count < low || tokens->count > high) { return "ERR SYNTAX"; }
    return "";
}
