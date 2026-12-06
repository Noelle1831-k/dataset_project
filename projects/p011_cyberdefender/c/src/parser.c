#include "app.h"

int tokenize(char *line, char **tokens, int max_tokens) {
    int n = 0;
    char *tok = strtok(line, " \t\r\n\v\f");
    while (tok != NULL && n < max_tokens) {
        tokens[n] = tok;
        n += 1;
        tok = strtok(NULL, " \t\r\n\v\f");
    }
    return n;
}

int parse_int(const char *text, int *out) {
    long value = 0;
    char *end = NULL;
    if (text == NULL || *text == '\0') {
        return 0;
    }
    value = strtol(text, &end, 10);
    if (end == text || *end != '\0') {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_range(const char *text, int low, int high, int *out) {
    int value = 0;
    if (!parse_int(text, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_id(const char *text) {
    size_t len = 0;
    size_t i = 0;
    if (text == NULL) {
        return 0;
    }
    len = strlen(text);
    if (len < 1 || len > 32) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        char ch = text[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '.' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int valid_tag(const char *text) {
    size_t len = 0;
    size_t i = 0;
    if (text == NULL) {
        return 0;
    }
    len = strlen(text);
    if (len < 1 || len > 16) {
        return 0;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return 0;
    }
    for (i = 1; i < len; i += 1) {
        char ch = text[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int parse_sev_conf(const char *sev_text, const char *conf_text, int *sev, int *conf) {
    int severity = 0;
    int confidence = 0;
    if (!parse_int(sev_text, &severity) || !parse_int(conf_text, &confidence)) {
        return 0;
    }
    if (severity < 1 || severity > 5 || confidence < 0 || confidence > 100) {
        return 0;
    }
    *sev = severity;
    *conf = confidence;
    return 1;
}
