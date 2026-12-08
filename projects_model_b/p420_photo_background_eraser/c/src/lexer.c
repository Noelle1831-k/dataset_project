#include "common.h"

static char lex_lower(char ch)
{
    return (char)tolower((unsigned char)ch);
}

static int lex_hex_value(char ch)
{
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    return -1;
}

StatusCode lex_parse_line(const char *line, ParsedLine *parsed)
{
    char buffer[512];
    char *token;
    size_t length = strlen(line);
    memset(parsed, 0, sizeof(*parsed));
    if (length >= sizeof(buffer)) {
        err_set("BAD_SYNTAX");
        return ST_ERROR;
    }
    strcpy(buffer, line);
    token = strtok(buffer, " \t\r\n");
    if (token == NULL) return ST_OK;
    if (strlen(token) >= CMD_LEN) {
        err_set("BAD_SYNTAX");
        return ST_ERROR;
    }
    strcpy(parsed->command, token);
    for (size_t index = 0; parsed->command[index] != '\0'; index++) {
        parsed->command[index] = (char)toupper((unsigned char)parsed->command[index]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL || parsed->arg_count >= MAX_ARGS) {
            err_set("BAD_SYNTAX");
            return ST_ERROR;
        }
        size_t key_len = (size_t)(equals - token);
        size_t value_len = strlen(equals + 1);
        if (key_len >= KEY_LEN || value_len >= VAL_LEN) {
            err_set("BAD_SYNTAX");
            return ST_ERROR;
        }
        for (size_t index = 0; index < key_len; index++) {
            token[index] = lex_lower(token[index]);
        }
        token[key_len] = '\0';
        for (int index = 0; index < parsed->arg_count; index++) {
            if (strcmp(parsed->args[index].key, token) == 0) {
                err_set("BAD_SYNTAX");
                return ST_ERROR;
            }
        }
        strcpy(parsed->args[parsed->arg_count].key, token);
        strcpy(parsed->args[parsed->arg_count].value, equals + 1);
        parsed->arg_count++;
    }
    return ST_OK;
}

int lex_find_arg(const ParsedLine *parsed, const char *key)
{
    for (int index = 0; index < parsed->arg_count; index++) {
        if (strcmp(parsed->args[index].key, key) == 0) return index;
    }
    return -1;
}

StatusCode lex_exact(const ParsedLine *parsed, const char **keys, int count,
                     const char **values)
{
    if (parsed->arg_count != count) {
        err_set("BAD_ARG");
        return ST_ERROR;
    }
    for (int index = 0; index < count; index++) {
        int found = lex_find_arg(parsed, keys[index]);
        if (found < 0) {
            err_set("BAD_ARG");
            return ST_ERROR;
        }
        values[index] = parsed->args[found].value;
    }
    return ST_OK;
}

StatusCode lex_decode_id(const char *raw, char *output)
{
    static const char alphabet[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-";
    size_t length = strlen(raw);
    if (length == 0 || length >= ID_LEN || strspn(raw, alphabet) != length) {
        err_set("BAD_ARG");
        return ST_ERROR;
    }
    strcpy(output, raw);
    return ST_OK;
}

StatusCode lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *output)
{
    int64_t value = 0;
    if (*raw == '\0' || strspn(raw, "0123456789") != strlen(raw)) {
        err_set("BAD_ARG");
        return ST_ERROR;
    }
    for (const char *cursor = raw; *cursor != '\0'; cursor++) {
        int digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) {
            err_set("BAD_ARG");
            return ST_ERROR;
        }
        value = value * 10 + digit;
        if (value > high) {
            err_set("BAD_ARG");
            return ST_ERROR;
        }
    }
    if (value < low) {
        err_set("BAD_ARG");
        return ST_ERROR;
    }
    *output = value;
    return ST_OK;
}

StatusCode lex_decode_color(const char *raw, int *output)
{
    const char *body = raw[0] == '#' ? raw + 1 : raw;
    int value = 0;
    if (strlen(body) != 6) {
        err_set("BAD_ARG");
        return ST_ERROR;
    }
    for (int index = 0; index < 6; index++) {
        int digit = lex_hex_value(body[index]);
        if (digit < 0) {
            err_set("BAD_ARG");
            return ST_ERROR;
        }
        value = value * 16 + digit;
    }
    *output = value;
    return ST_OK;
}

void lex_color_text(int value, char *output, size_t capacity)
{
    snprintf(output, capacity, "#%06X", value & 0xFFFFFF);
}
