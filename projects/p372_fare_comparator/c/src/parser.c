#include "app.h"

int tokenize_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < max_tokens) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool valid_id(const char *text) {
    int length = (int)strlen(text);
    if (length == 0 || length > MAX_ID) {
        return false;
    }
    int i = 0;
    while (i < length) {
        char ch = text[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_ll(const char *text, long long low, long long high, long long *out) {
    if (text == NULL || text[0] == '\0' || strlen(text) > 18) {
        return false;
    }
    int start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (text[start] == '\0') {
        return false;
    }
    int i = start;
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        i += 1;
    }
    long long value = 0;
    if (text[0] == '-') {
        value = -atoll(text + 1);
    } else if (text[0] == '+') {
        value = atoll(text + 1);
    } else {
        value = atoll(text);
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool normalize_mode(const char *text, char *out) {
    if (text == NULL) {
        return false;
    }
    int length = (int)strlen(text);
    if (length == 0 || length >= 12) {
        return false;
    }
    int i = 0;
    while (i < length) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        out[i] = ch;
        i += 1;
    }
    out[length] = '\0';
    if (strcmp(out, "ALL") == 0 || strcmp(out, "PUBLIC") == 0 ||
        strcmp(out, "RIDESHARE") == 0 || strcmp(out, "TAXI") == 0) {
        return true;
    }
    return false;
}

long long parse_limit(const char *text) {
    long long value = 0;
    if (!parse_ll(text, 1, MAX_LIMIT, &value)) {
        return -1;
    }
    return value;
}

bool split_compare(char *tokens[], int count, CompareArgs *args) {
    args->limit = 5;
    args->mode[0] = '\0';
    args->error[0] = '\0';
    if (count > 1) {
        strncpy(args->trip_id, tokens[1], MAX_ID);
        args->trip_id[MAX_ID] = '\0';
    }
    if (count == 3) {
        char first = tokens[2][0];
        if ((first >= '0' && first <= '9') || first == '-' || first == '+') {
            long long value = parse_limit(tokens[2]);
            if (value < 0) {
                strcpy(args->error, "LIMIT");
                return false;
            }
            args->limit = (int)value;
        } else if (!normalize_mode(tokens[2], args->mode)) {
            strcpy(args->error, "MODE");
            return false;
        }
    } else if (count == 4) {
        if (!normalize_mode(tokens[2], args->mode)) {
            strcpy(args->error, "MODE");
            return false;
        }
        long long value = parse_limit(tokens[3]);
        if (value < 0) {
            strcpy(args->error, "LIMIT");
            return false;
        }
        args->limit = (int)value;
    } else if (count > 4) {
        strcpy(args->error, "ARGS");
        return false;
    }
    return true;
}

void upper_copy(const char *text, char *out, int capacity) {
    int length = (int)strlen(text);
    if (length >= capacity) {
        length = capacity - 1;
    }
    int i = 0;
    while (i < length) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        out[i] = ch;
        i += 1;
    }
    out[length] = '\0';
}
