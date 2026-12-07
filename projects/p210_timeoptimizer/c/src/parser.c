#include "app.h"

int tok_split(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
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
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_uint(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (strlen(text) > 9) {
        return 0;
    }
    long long accum = 0;
    int index = 0;
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        accum = accum * 10 + (long long)(text[index] - '0');
        index += 1;
    }
    *value = (int)accum;
    return 1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int parse_deps(const char *text, int self_id, int *out, int *nout) {
    *nout = 0;
    if (strcmp(text, "-") == 0) {
        return 1;
    }
    if (text[0] == '\0') {
        return 0;
    }
    const char *cursor = text;
    while (true) {
        const char *comma = strchr(cursor, ',');
        size_t length = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        if (length == 0 || length > 16) {
            return 0;
        }
        char piece[24];
        memcpy(piece, cursor, length);
        piece[length] = '\0';
        int dep = 0;
        if (!parse_uint(piece, &dep)) {
            return 0;
        }
        if (!in_range(dep, 1, MAX_ID) || dep == self_id) {
            return 0;
        }
        for (int i = 0; i < *nout; i += 1) {
            if (out[i] == dep) {
                return 0;
            }
        }
        if (*nout >= CAP_DEPS) {
            return 0;
        }
        out[*nout] = dep;
        *nout += 1;
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    return 1;
}

void format_deps(const int *deps, int ndeps, char *out, int cap) {
    if (ndeps <= 0) {
        snprintf(out, (size_t)cap, "-");
        return;
    }
    int used = 0;
    out[0] = '\0';
    for (int i = 0; i < ndeps; i += 1) {
        if (i > 0 && used < cap - 1) {
            out[used] = ',';
            used += 1;
            out[used] = '\0';
        }
        char number[16];
        snprintf(number, sizeof(number), "%d", deps[i]);
        for (int k = 0; number[k] != '\0' && used < cap - 1; k += 1) {
            out[used] = number[k];
            used += 1;
        }
        out[used] = '\0';
    }
}
