#include "common.h"

bool lex_line(char *line, LexedLine *out)
{
    memset(out, 0, sizeof(*out));
    char *text = line;
    while (*text != '\0' && isspace((unsigned char)*text)) {
        text++;
    }
    size_t length = strlen(text);
    while (length > 0 && isspace((unsigned char)text[length - 1])) {
        length--;
    }
    text[length] = '\0';
    if (length == 0) {
        return false;
    }
    char *cursor = text;
    char *stop = cursor;
    while (*stop != '\0' && !isspace((unsigned char)*stop)) {
        stop++;
    }
    if (*stop != '\0') {
        *stop = '\0';
        stop++;
    }
    size_t command_len = strlen(cursor);
    if (command_len >= sizeof(out->command)) {
        command_len = sizeof(out->command) - 1;
    }
    for (size_t i = 0; i < command_len; i++) {
        out->command[i] = (char)toupper((unsigned char)cursor[i]);
    }
    out->command[command_len] = '\0';
    cursor = stop;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
        if (out->argc < MAX_ARGS) {
            out->args[out->argc] = start;
            out->argc++;
        }
    }
    out->present = true;
    return true;
}

bool lex_is_token(const char *text)
{
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

IntResult lex_parse_int(const char *text)
{
    IntResult result;
    result.ok = false;
    result.value = 0;
    result.error = "BAD_INT";
    size_t length = strlen(text);
    if (length == 0 || length > 12) {
        return result;
    }
    int64_t value = 0;
    for (size_t i = 0; i < length; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return result;
        }
        value = value * 10 + (text[i] - '0');
    }
    result.ok = true;
    result.value = value;
    result.error = NULL;
    return result;
}

IntResult lex_parse_bounded(const char *text, int64_t low, int64_t high)
{
    IntResult result = lex_parse_int(text);
    if (!result.ok) {
        return result;
    }
    if (result.value < low || result.value > high) {
        result.ok = false;
        result.error = "BAD_RANGE";
    }
    return result;
}

const char *lex_parse_field(const char *text)
{
    char field[16];
    size_t length = strlen(text);
    if (length >= sizeof(field)) {
        return NULL;
    }
    for (size_t i = 0; i < length; i++) {
        field[i] = (char)tolower((unsigned char)text[i]);
    }
    field[length] = '\0';
    if (strcmp(field, "volume") == 0 || strcmp(field, "capacity") == 0 ||
        strcmp(field, "freeflow") == 0 || strcmp(field, "status") == 0) {
        return strcmp(field, "volume") == 0 ? "volume" :
               strcmp(field, "capacity") == 0 ? "capacity" :
               strcmp(field, "freeflow") == 0 ? "freeflow" : "status";
    }
    return NULL;
}

const char *lex_parse_status(const char *text)
{
    char status[8];
    size_t length = strlen(text);
    if (length >= sizeof(status)) {
        return NULL;
    }
    for (size_t i = 0; i < length; i++) {
        status[i] = (char)toupper((unsigned char)text[i]);
    }
    status[length] = '\0';
    if (strcmp(status, "OPEN") == 0) {
        return "OPEN";
    }
    if (strcmp(status, "CLOSED") == 0) {
        return "CLOSED";
    }
    return NULL;
}
