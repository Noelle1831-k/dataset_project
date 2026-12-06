#include "app.h"

void set_text(char *dest, size_t cap, const char *source) {
    size_t index = 0;
    if (cap == 0) {
        return;
    }
    while (index + 1 < cap && source[index] != '\0') {
        dest[index] = source[index];
        index += 1;
    }
    dest[index] = '\0';
}

bool is_ident(const char *tok) {
    size_t len = strlen(tok);
    size_t i = 0;
    if (len < 1 || len > 16) {
        return false;
    }
    while (i < len) {
        char ch = tok[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!(alpha || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool is_field(const char *tok) {
    size_t len = strlen(tok);
    size_t i = 0;
    if (len < 1 || len > 12) {
        return false;
    }
    while (i < len) {
        if (tok[i] < 'a' || tok[i] > 'z') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool is_role(const char *tok) {
    return strcmp(tok, "student") == 0 || strcmp(tok, "grad") == 0 ||
           strcmp(tok, "pro") == 0;
}

bool parse_int(const char *tok, int *value) {
    size_t len = strlen(tok);
    size_t i = 0;
    int sign = 1;
    int number = 0;
    if (len < 1 || len > 8) {
        return false;
    }
    if (tok[0] == '-') {
        sign = -1;
        i = 1;
    }
    if (i == len) {
        return false;
    }
    while (i < len) {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
        number = number * 10 + (tok[i] - '0');
        i += 1;
    }
    *value = sign * number;
    return true;
}

bool in_range(const char *tok, int low, int high, int *value) {
    int parsed = 0;
    if (!parse_int(tok, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool normalize_text(char **words, int count, char *out) {
    int i = 0;
    size_t length = 0;
    out[0] = '\0';
    if (count < 1) {
        return false;
    }
    while (i < count) {
        size_t j = 0;
        if (i > 0) {
            if (length >= 60) {
                return false;
            }
            out[length] = ' ';
            length += 1;
            out[length] = '\0';
        }
        while (words[i][j] != '\0') {
            unsigned char code = (unsigned char)words[i][j];
            if (length >= 60 || code < 33 || code > 126) {
                return false;
            }
            if (words[i][j] == '"' || words[i][j] == '\\') {
                return false;
            }
            out[length] = words[i][j];
            length += 1;
            out[length] = '\0';
            j += 1;
        }
        i += 1;
    }
    return length > 0;
}

char *trim_line(char *line) {
    size_t start = 0;
    size_t finish = strlen(line);
    while (line[start] == ' ' || line[start] == '\t' || line[start] == '\r' ||
           line[start] == '\n' || line[start] == '\f' || line[start] == '\v') {
        start += 1;
    }
    while (finish > start) {
        char ch = line[finish - 1];
        if (!(ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
              ch == '\f' || ch == '\v')) {
            break;
        }
        finish -= 1;
    }
    line[finish] = '\0';
    return line + start;
}

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n\f\v");
    while (token != NULL && count < max_tokens) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n\f\v");
    }
    return count;
}
