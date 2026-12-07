#include "app.h"

void split_line(const char *line, TokenList *out) {
    const char *cursor = line;
    out->count = 0;
    while (*cursor != '\0' && out->count < MAX_TOKENS) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        size_t length = 0;
        while (cursor[length] != '\0' && !isspace((unsigned char)cursor[length])) {
            length++;
        }
        if (length >= MAX_TOKEN) {
            length = MAX_TOKEN - 1;
        }
        memcpy(out->tokens[out->count], cursor, length);
        out->tokens[out->count][length] = '\0';
        out->count++;
        cursor += length;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
    }
}

int parse_int_token(const char *token, int lo, int hi, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    for (size_t i = start; token[i] != '\0'; i++) {
        if (token[i] < '0' || token[i] > '9') {
            return 0;
        }
    }
    long value = strtol(token, NULL, 10);
    if (value < (long)lo || value > (long)hi) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return 0;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = token[i];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int valid_instrument(const char *token) {
    char lowered[MAX_INSTRUMENT];
    lower_copy(token, lowered, sizeof(lowered));
    return strcmp(lowered, "drum") == 0 || strcmp(lowered, "bass") == 0 ||
           strcmp(lowered, "keys") == 0 || strcmp(lowered, "lead") == 0 ||
           strcmp(lowered, "pad") == 0;
}

int parse_pattern(const char *token, int *beats_out) {
    const char *cursor = token;
    char part[128];
    int steps = 0;
    int beats = 0;
    if (token[0] == '\0') {
        return 0;
    }
    while (true) {
        const char *comma = strchr(cursor, ',');
        size_t length = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        if (length < 1 || length >= sizeof(part)) {
            return 0;
        }
        memcpy(part, cursor, length);
        part[length] = '\0';
        char *colon = strchr(part, ':');
        if (colon == NULL || strchr(colon + 1, ':') != NULL) {
            return 0;
        }
        *colon = '\0';
        int pitch = 0;
        int length_beats = 0;
        if (!parse_int_token(part, 0, 127, &pitch)) {
            return 0;
        }
        if (!parse_int_token(colon + 1, 1, 8, &length_beats)) {
            return 0;
        }
        steps++;
        beats += length_beats;
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    if (steps < 1 || steps > 32 || beats > 256) {
        return 0;
    }
    *beats_out = beats;
    return 1;
}

int parse_active(const char *token, int *out) {
    return parse_int_token(token, 0, 1, out);
}

void lower_copy(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}

void upper_copy(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = (char)toupper((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}
