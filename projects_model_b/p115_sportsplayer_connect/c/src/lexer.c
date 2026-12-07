#include "common.h"

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < max_tokens) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool lex_int(const char *raw, int64_t low, int64_t high, int64_t *value) {
    if (raw == NULL || *raw == '\0' || strlen(raw) > 9) {
        return false;
    }
    int64_t decoded = 0;
    for (const char *p = raw; *p != '\0'; p += 1) {
        if (!isdigit((unsigned char)*p)) {
            return false;
        }
        decoded = decoded * 10 + (int64_t)(*p - '0');
    }
    if (decoded < low || decoded > high) {
        return false;
    }
    *value = decoded;
    return true;
}

bool lex_name(const char *raw) {
    size_t length = strlen(raw);
    if (length < 1 || length > 16) {
        return false;
    }
    for (const char *p = raw; *p != '\0'; p += 1) {
        unsigned char code = (unsigned char)*p;
        if (!isalpha(code) || code > 127) {
            return false;
        }
    }
    return true;
}

bool lex_sport(const char *raw) {
    static const char *sports[] = {"basketball", "cycling", "running", "soccer", "tennis"};
    for (size_t i = 0; i < sizeof(sports) / sizeof(sports[0]); i += 1) {
        if (strcmp(raw, sports[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool lex_assignment(char *token, char **field, char **value) {
    char *equal = strchr(token, '=');
    if (equal == NULL || equal == token || equal[1] == '\0' || strchr(equal + 1, '=') != NULL) {
        return false;
    }
    *equal = '\0';
    *field = token;
    *value = equal + 1;
    static const char *fields[] = {"name", "sport", "skill", "avail"};
    for (size_t i = 0; i < sizeof(fields) / sizeof(fields[0]); i += 1) {
        if (strcmp(*field, fields[i]) == 0) {
            return true;
        }
    }
    return false;
}
