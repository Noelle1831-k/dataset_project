#include "app.h"

int app_tokenize(const char *line, char tokens[][APP_TOKEN_MAX], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < APP_TOKEN_MAX - 1) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

bool app_parse_int(const char *text, int low, int high, int *value) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    const char *digits = text;
    if (*digits == '+' || *digits == '-') {
        digits += 1;
    }
    if (*digits == '\0') {
        return false;
    }
    while (*digits != '\0') {
        if (!isdigit((unsigned char)*digits)) {
            return false;
        }
        digits += 1;
    }
    errno = 0;
    char *end = NULL;
    long parsed = strtol(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool app_valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    int length = 0;
    while (text[length] != '\0') {
        char ch = text[length];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        }
        length += 1;
        if (length > APP_ID_MAX) {
            return false;
        }
    }
    return length > 0;
}

bool app_parse_lang(const char *text, char out[5]) {
    if (text == NULL || strlen(text) > 3) {
        return false;
    }
    int index = 0;
    while (text[index] != '\0') {
        out[index] = (char)tolower((unsigned char)text[index]);
        index += 1;
    }
    out[index] = '\0';
    if (strcmp(out, "py") == 0 || strcmp(out, "js") == 0 ||
        strcmp(out, "cpp") == 0 || strcmp(out, "c") == 0) {
        return true;
    }
    return false;
}

bool app_parse_lang_filter(const char *text, char out[5]) {
    if (text != NULL && strcmp(text, "*") == 0) {
        strcpy(out, "*");
        return true;
    }
    return app_parse_lang(text, out);
}
