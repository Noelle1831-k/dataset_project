#include "common.h"

static bool lex_key_ok(const char *key)
{
    for (const char *p = key; *p != '\0'; ++p) {
        unsigned char ch = (unsigned char)*p;
        if (!isalnum(ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

static void lex_lower(char *text)
{
    for (char *p = text; *p != '\0'; ++p) {
        *p = (char)tolower((unsigned char)*p);
    }
}

static const Param *lex_find(const ParamList *params, const char *key)
{
    for (int i = 0; i < params->count; ++i) {
        if (strcmp(params->items[i].key, key) == 0) {
            return &params->items[i];
        }
    }
    return NULL;
}

const char *lex_get(const ParamList *params, const char *key)
{
    const Param *param = lex_find(params, key);
    return param == NULL ? NULL : param->value;
}

StatusCode lex_parse(const char *line, char *command, ParamList *params)
{
    char buffer[512];
    if (strlen(line) >= sizeof(buffer)) {
        return ST_SYNTAX;
    }
    strcpy(buffer, line);
    params->count = 0;
    char *token = strtok(buffer, " \t\r\n");
    if (token == NULL) {
        return ST_SYNTAX;
    }
    snprintf(command, 16, "%s", token);
    for (char *p = command; *p != '\0'; ++p) {
        *p = (char)toupper((unsigned char)*p);
    }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0' || params->count >= PARAM_MAX) {
            return ST_SYNTAX;
        }
        *eq = '\0';
        if (!lex_key_ok(token)) {
            return ST_BAD_KEY;
        }
        if (lex_find(params, token) != NULL) {
            return ST_SYNTAX;
        }
        Param *slot = &params->items[params->count];
        snprintf(slot->key, sizeof(slot->key), "%s", token);
        lex_lower(slot->key);
        snprintf(slot->value, sizeof(slot->value), "%s", eq + 1);
        params->count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_VALUE;
    }
    size_t at = 0;
    int64_t sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        at = 1;
    }
    if (text[at] == '\0') {
        return ST_BAD_VALUE;
    }
    int64_t total = 0;
    for (; text[at] != '\0'; ++at) {
        char ch = text[at];
        if (ch < '0' || ch > '9') {
            return ST_BAD_VALUE;
        }
        total = total * 10 + (ch - '0');
        if (total > high + 1) {
            return ST_BAD_VALUE;
        }
    }
    total *= sign;
    if (total < low || total > high) {
        return ST_BAD_VALUE;
    }
    *out = total;
    return ST_OK;
}

StatusCode lex_id(const char *text, char *out, size_t cap)
{
    if (text == NULL || strlen(text) == 0 || strlen(text) > 12 || cap < ID_SIZE) {
        return ST_BAD_VALUE;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        unsigned char ch = (unsigned char)*p;
        if (!isalnum(ch) && ch != '-' && ch != '_' && ch != '.') {
            return ST_BAD_VALUE;
        }
    }
    snprintf(out, cap, "%s", text);
    return ST_OK;
}

StatusCode lex_name(const char *text, char *out, size_t cap)
{
    if (text == NULL || strlen(text) == 0 || strlen(text) > 24 || cap < NAME_SIZE) {
        return ST_BAD_VALUE;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        unsigned char ch = (unsigned char)*p;
        if (!isalnum(ch) && ch != '-' && ch != '_' && ch != '.') {
            return ST_BAD_VALUE;
        }
    }
    snprintf(out, cap, "%s", text);
    return ST_OK;
}

const char *st_code_name(StatusCode code)
{
    static const char *names[] = {
        "OK", "SYNTAX", "BAD_KEY", "MISSING_ID", "DUP_ID", "UNKNOWN_ID",
        "BAD_CLASS", "BAD_VALUE", "BAD_WEATHER", "BAD_STATUS", "BAD_SORT",
        "BAD_ORDER", "BAD_RANGE", "EMPTY", "UNKNOWN_CMD", "INTERNAL"
    };
    int index = (int)code;
    if (index < 0 || index >= (int)(sizeof(names) / sizeof(names[0]))) {
        return "INTERNAL";
    }
    return names[index];
}
