#include "app.h"

const char *ERR_SYNTAX = "SYNTAX";
const char *ERR_ID = "ID";
const char *ERR_TYPE = "TYPE";
const char *ERR_ARG = "ARG";
const char *ERR_DUP = "DUP";
const char *ERR_NOENT = "NOENT";
const char *ERR_LIMIT = "LIMIT";
const char *ERR_STATE = "STATE";

int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r') {
        return 1;
    }
    if (ch == '\n' || ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

int split_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            if (length < MAX_TOKEN - 1) {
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

int parse_units(const char *text, int low, int high, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t length = strlen(text);
    if (length > 5) {
        return 0;
    }
    int total = 0;
    size_t i = 0;
    while (i < length) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        total = total * 10 + (int)(ch - '0');
        i += 1;
    }
    if (total < low || total > high) {
        return 0;
    }
    *out = total;
    return 1;
}

int valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        char ch = text[i];
        int alnum = 0;
        if (ch >= 'a' && ch <= 'z') {
            alnum = 1;
        } else if (ch >= 'A' && ch <= 'Z') {
            alnum = 1;
        } else if (ch >= '0' && ch <= '9') {
            alnum = 1;
        }
        if (!alnum && ch != '_' && ch != '-') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int valid_title(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length < 1 || length > 24) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        int code = (int)text[i];
        if (code < 33 || code > 126) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int valid_type(const char *text) {
    if (text == NULL) {
        return 0;
    }
    return strcmp(text, "LETTER") == 0 || strcmp(text, "MEMO") == 0 ||
           strcmp(text, "REPORT") == 0 || strcmp(text, "SLIDES") == 0;
}

int valid_kind(const char *text) {
    if (text == NULL) {
        return 0;
    }
    return strcmp(text, "TEXT") == 0 || strcmp(text, "TABLE") == 0 ||
           strcmp(text, "IMAGE") == 0;
}

int valid_style(const char *text) {
    if (text == NULL) {
        return 0;
    }
    return strcmp(text, "COMPACT") == 0 || strcmp(text, "NORMAL") == 0 ||
           strcmp(text, "WIDE") == 0;
}

int is_command(const char *verb) {
    if (verb == NULL) {
        return 0;
    }
    if (strcmp(verb, "DOC") == 0) {
        return 1;
    }
    if (strcmp(verb, "ADD") == 0) {
        return 1;
    }
    if (strcmp(verb, "EDIT") == 0) {
        return 1;
    }
    if (strcmp(verb, "DEL") == 0) {
        return 1;
    }
    if (strcmp(verb, "LAYOUT") == 0) {
        return 1;
    }
    if (strcmp(verb, "PAGE") == 0) {
        return 1;
    }
    if (strcmp(verb, "RANK") == 0) {
        return 1;
    }
    if (strcmp(verb, "STATS") == 0) {
        return 1;
    }
    if (strcmp(verb, "UNDO") == 0) {
        return 1;
    }
    return 0;
}
