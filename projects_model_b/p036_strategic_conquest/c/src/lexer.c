#include "common.h"

static void set_error(Request *request, const char *code) {
    snprintf(request->error, sizeof(request->error), "%s", code);
}

static const char *trim_start(const char *text) {
    while (*text != '\0' && isspace((unsigned char)*text)) text++;
    return text;
}

int lex_parse_request(const char *line, Request *request) {
    char buffer[MAX_LINE + 1];
    const char *start = trim_start(line);
    size_t length = strlen(start);
    while (length > 0 && isspace((unsigned char)start[length - 1])) length--;
    memset(request, 0, sizeof(*request));
    if (length == 0) return 1;
    if (length > MAX_LINE) { set_error(request, "ERR SYNTAX"); return 0; }
    memcpy(buffer, start, length);
    buffer[length] = '\0';
    char *token = strtok(buffer, " \t\r\n");
    if (token == NULL) return 1;
    if (strlen(token) >= sizeof(request->verb)) { set_error(request, "ERR SYNTAX"); return 0; }
    snprintf(request->verb, sizeof(request->verb), "%s", token);
    for (size_t i = 0; request->verb[i] != '\0'; i++) request->verb[i] = (char)toupper((unsigned char)request->verb[i]);
    static const char *const verbs[] = {"INIT", "REGISTER", "ACT", "ROLLBACK", "FILTER", "REPORT", "EXIT", "QUIT"};
    bool known = false;
    for (size_t i = 0; i < sizeof(verbs) / sizeof(verbs[0]); i++) {
        if (strcmp(request->verb, verbs[i]) == 0) known = true;
    }
    if (!known) { set_error(request, "ERR CMD"); return 0; }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (request->field_count >= MAX_FIELDS) { set_error(request, "ERR SYNTAX"); return 0; }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') { set_error(request, "ERR SYNTAX"); return 0; }
        size_t key_length = (size_t)(equals - token);
        size_t value_length = strlen(equals + 1);
        if (key_length >= sizeof(request->fields[0].key) || value_length >= sizeof(request->fields[0].value)) {
            set_error(request, "ERR SYNTAX");
            return 0;
        }
        Field *field = &request->fields[request->field_count];
        memcpy(field->key, token, key_length);
        field->key[key_length] = '\0';
        snprintf(field->value, sizeof(field->value), "%s", equals + 1);
        for (int i = 0; i < request->field_count; i++) {
            if (strcmp(request->fields[i].key, field->key) == 0) { set_error(request, "ERR SYNTAX"); return 0; }
        }
        request->field_count++;
    }
    return 1;
}

const char *lex_field(const Request *request, const char *key) {
    for (int i = 0; i < request->field_count; i++) {
        if (strcmp(request->fields[i].key, key) == 0) return request->fields[i].value;
    }
    return NULL;
}

bool lex_parse_integer(const char *raw, int64_t low, int64_t high, int64_t *value, char *error) {
    if (raw == NULL || raw[0] == '\0') { snprintf(error, 24, "%s", "ERR ARG"); return false; }
    size_t start = (raw[0] == '+' || raw[0] == '-') ? 1U : 0U;
    if (raw[start] == '\0') { snprintf(error, 24, "%s", "ERR ARG"); return false; }
    for (size_t i = start; raw[i] != '\0'; i++) {
        if (!isdigit((unsigned char)raw[i])) { snprintf(error, 24, "%s", "ERR ARG"); return false; }
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(raw, &end, 10);
    if (errno != 0 || end == NULL || *end != '\0') { snprintf(error, 24, "%s", "ERR ARG"); return false; }
    if ((int64_t)parsed < low || (int64_t)parsed > high) {
        snprintf(error, 24, "%s", "ERR BOUNDS");
        return false;
    }
    *value = (int64_t)parsed;
    return true;
}

bool lex_parse_identifier(const char *raw, char *output, char *error) {
    if (raw == NULL) { snprintf(error, 24, "%s", "ERR ARG"); return false; }
    size_t length = strlen(raw);
    if (length < 1 || length > 12) { snprintf(error, 24, "%s", "ERR ARG"); return false; }
    for (size_t i = 0; i < length; i++) {
        if (!isalnum((unsigned char)raw[i]) && raw[i] != '_') {
            snprintf(error, 24, "%s", "ERR ARG");
            return false;
        }
    }
    snprintf(output, MAX_ID, "%s", raw);
    return true;
}

bool lex_unknown(const Request *request, const char *const allowed[], int count) {
    for (int i = 0; i < request->field_count; i++) {
        bool found = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(request->fields[i].key, allowed[j]) == 0) found = true;
        }
        if (!found) return true;
    }
    return false;
}

bool lex_missing(const Request *request, const char *const required[], int count) {
    for (int i = 0; i < count; i++) {
        if (lex_field(request, required[i]) == NULL) return true;
    }
    return false;
}
