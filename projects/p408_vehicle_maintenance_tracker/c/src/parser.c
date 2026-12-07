#include "app.h"

bool split_line(char *line, char **tokens, int max_tokens, int *out_count) {
    int count = 0;
    char *pos = line;
    while (*pos != '\0') {
        while (*pos == ' ' || *pos == '\t' || *pos == '\r' || *pos == '\n') {
            pos++;
        }
        if (*pos == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = pos;
        count++;
        while (*pos != '\0' && *pos != ' ' && *pos != '\t' &&
               *pos != '\r' && *pos != '\n') {
            pos++;
        }
        if (*pos != '\0') {
            *pos = '\0';
            pos++;
        }
    }
    *out_count = count;
    return count > 0;
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > ID_MAX) {
        return false;
    }
    size_t i = 0;
    while (i < length) {
        unsigned char ch = (unsigned char)text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_' || ch == '-')) {
            return false;
        }
        i++;
    }
    return true;
}

bool parse_integer(const char *text, long long *value) {
    if (*text == '\0') {
        return false;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (text[pos] == '\0') {
        return false;
    }
    long long acc = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (acc > 3000000000LL) {
            acc = 3000000000LL;
        } else {
            acc = acc * 10 + (long long)(ch - '0');
        }
        pos++;
    }
    *value = sign * acc;
    return true;
}

bool integer_range(const char *text, long long low, long long high,
                   long long *value, char *err) {
    long long parsed = 0;
    if (!parse_integer(text, &parsed)) {
        snprintf(err, 8, "INT");
        return false;
    }
    if (parsed < low || parsed > high) {
        snprintf(err, 8, "RANGE");
        return false;
    }
    *value = parsed;
    return true;
}

Parsed parse_command(char **tokens, int count) {
    Parsed result;
    memset(&result, 0, sizeof(result));
    if (count == 0) {
        return result;
    }
    snprintf(result.cmd, sizeof(result.cmd), "%s", tokens[0]);
    if (strcmp(tokens[0], "QUIT") == 0) {
        if (count != 1) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ARGS");
        } else {
            result.is_quit = true;
        }
        return result;
    }
    if (strcmp(tokens[0], "ADD") == 0) {
        if (count != 4) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ARGS");
            return result;
        }
        if (!valid_id(tokens[1])) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ID");
            return result;
        }
        if (!integer_range(tokens[2], 1, 1000000, &result.a, result.err)) {
            result.is_error = true;
            return result;
        }
        if (!integer_range(tokens[3], 0, MILE_CAP, &result.b, result.err)) {
            result.is_error = true;
            return result;
        }
        snprintf(result.vid, sizeof(result.vid), "%s", tokens[1]);
        return result;
    }
    if (strcmp(tokens[0], "SERVICE") == 0) {
        if (count != 5) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ARGS");
            return result;
        }
        if (!valid_id(tokens[1])) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ID");
            return result;
        }
        if (!integer_range(tokens[2], 0, MILE_CAP, &result.a, result.err)) {
            result.is_error = true;
            return result;
        }
        if (!integer_range(tokens[3], 0, 1000000000, &result.b, result.err)) {
            result.is_error = true;
            return result;
        }
        if (strcmp(tokens[4], "OIL") != 0 && strcmp(tokens[4], "TIRE") != 0 &&
            strcmp(tokens[4], "BRAKE") != 0 &&
            strcmp(tokens[4], "INSPECT") != 0) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "TYPE");
            return result;
        }
        snprintf(result.vid, sizeof(result.vid), "%s", tokens[1]);
        snprintf(result.stype, sizeof(result.stype), "%s", tokens[4]);
        return result;
    }
    if (strcmp(tokens[0], "DRIVE") == 0) {
        if (count != 3) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ARGS");
            return result;
        }
        if (!valid_id(tokens[1])) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ID");
            return result;
        }
        if (!integer_range(tokens[2], 1, 1000000000, &result.a, result.err)) {
            result.is_error = true;
            return result;
        }
        snprintf(result.vid, sizeof(result.vid), "%s", tokens[1]);
        return result;
    }
    if (strcmp(tokens[0], "DUE") == 0) {
        if (count != 2) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ARGS");
            return result;
        }
        if (!integer_range(tokens[1], 0, MILE_CAP, &result.a, result.err)) {
            result.is_error = true;
            return result;
        }
        return result;
    }
    if (strcmp(tokens[0], "HIST") == 0) {
        if (count != 2) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ARGS");
            return result;
        }
        if (!valid_id(tokens[1])) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ID");
            return result;
        }
        snprintf(result.vid, sizeof(result.vid), "%s", tokens[1]);
        return result;
    }
    if (strcmp(tokens[0], "RANK") == 0) {
        if (count != 2) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ARGS");
            return result;
        }
        if (!integer_range(tokens[1], 1, 1000, &result.a, result.err)) {
            result.is_error = true;
            return result;
        }
        return result;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            result.is_error = true;
            snprintf(result.err, sizeof(result.err), "ARGS");
        }
        return result;
    }
    result.is_error = true;
    snprintf(result.err, sizeof(result.err), "CMD");
    return result;
}
