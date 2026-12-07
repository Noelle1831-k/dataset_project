#include "common.h"
#include <errno.h>

static int all_letters(const char *text)
{
    int index;
    if (text[0] == '\0') {
        return 0;
    }
    for (index = 0; text[index] != '\0'; index++) {
        if (!isalpha((unsigned char)text[index])) {
            return 0;
        }
    }
    return 1;
}

static int key_valid(const char *text)
{
    size_t index;
    size_t length = strlen(text);
    if (length == 0 || length > MAX_KEY) {
        return 0;
    }
    for (index = 0; index < length; index++) {
        if (!isalpha((unsigned char)text[index]) && text[index] != '_') {
            return 0;
        }
    }
    return 1;
}

void lex_decode(const char *line, ParsedLine *out)
{
    char work[4096];
    char *token;
    size_t length;
    memset(out, 0, sizeof(*out));
    snprintf(work, sizeof(work), "%s", line);
    token = strtok(work, " \t\r\n");
    if (token == NULL) {
        out->blank = true;
        return;
    }
    length = strlen(token);
    if (length == 0 || length >= sizeof(out->command) || !all_letters(token)) {
        snprintf(out->error, sizeof(out->error), "BAD_SYNTAX");
        return;
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    for (size_t index = 0; index < length; index++) {
        out->command[index] = (char)toupper((unsigned char)out->command[index]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char key[MAX_KEY + 1];
        char value[MAX_VALUE + 1];
        char *equals;
        size_t key_length;
        if (out->arg_count >= MAX_ARGS) {
            snprintf(out->error, sizeof(out->error), "BAD_SYNTAX");
            return;
        }
        equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            snprintf(out->error, sizeof(out->error), "BAD_SYNTAX");
            return;
        }
        key_length = (size_t)(equals - token);
        if (key_length > MAX_KEY || strlen(equals + 1) > MAX_VALUE) {
            snprintf(out->error, sizeof(out->error), "BAD_SYNTAX");
            return;
        }
        snprintf(key, sizeof(key), "%s", token);
        key[key_length] = '\0';
        snprintf(value, sizeof(value), "%s", equals + 1);
        for (size_t index = 0; index < key_length; index++) {
            key[index] = (char)tolower((unsigned char)key[index]);
        }
        if (!key_valid(key)) {
            snprintf(out->error, sizeof(out->error), "BAD_SYNTAX");
            return;
        }
        for (int index = 0; index < out->arg_count; index++) {
            if (strcmp(out->keys[index], key) == 0) {
                snprintf(out->error, sizeof(out->error), "DUPLICATE_ARG");
                return;
            }
        }
        snprintf(out->keys[out->arg_count], MAX_KEY + 1, "%s", key);
        snprintf(out->values[out->arg_count], MAX_VALUE + 1, "%s", value);
        out->arg_count++;
    }
}

const char *lex_arg(const ParsedLine *line, const char *key)
{
    int index;
    for (index = 0; index < line->arg_count; index++) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->values[index];
        }
    }
    return NULL;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         int64_t *value)
{
    char *end = NULL;
    long long parsed;
    size_t index = 0;
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (text[0] == '+' || text[0] == '-') {
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    for (; text[index] != '\0'; index++) {
        if (!isdigit((unsigned char)text[index])) {
            return ST_BAD_ARG;
        }
    }
    errno = 0;
    parsed = strtoll(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0') {
        return ST_BAD_ARG;
    }
    if ((int64_t)parsed < low || (int64_t)parsed > high) {
        return ST_BAD_ARG;
    }
    *value = (int64_t)parsed;
    return ST_OK;
}

int lex_valid_id(const char *text, char *out)
{
    size_t index;
    size_t length;
    if (text == NULL) {
        return 0;
    }
    length = strlen(text);
    if (length == 0 || length > MAX_ID ||
        !isalpha((unsigned char)text[0])) {
        return 0;
    }
    for (index = 0; index < length; index++) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_') {
            return 0;
        }
    }
    for (index = 0; index < length; index++) {
        out[index] = (char)toupper((unsigned char)text[index]);
    }
    out[length] = '\0';
    return 1;
}

int lex_valid_name(const char *text, int low, int high, char *out)
{
    int length;
    int index;
    if (text == NULL) {
        return 0;
    }
    length = (int)strlen(text);
    if (length < low || length > high) {
        return 0;
    }
    for (index = 0; index < length; index++) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_' &&
            text[index] != '-') {
            return 0;
        }
    }
    snprintf(out, (size_t)high + 1, "%s", text);
    return 1;
}
