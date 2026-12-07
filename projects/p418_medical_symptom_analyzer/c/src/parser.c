#include "app.h"

static int digits_only(const char *text, size_t start) {
    size_t index = start;
    if (text[index] == '\0') {
        return 0;
    }
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

const char *parse_int(const char *text, int low, int high, int *out) {
    size_t start = 0;
    long long value = 0;
    char *end = NULL;
    char canonical[64];
    if (text == NULL || text[0] == '\0') {
        return "ARG";
    }
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (!digits_only(text, start)) {
        return "ARG";
    }
    errno = 0;
    value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return "RANGE";
    }
    snprintf(canonical, sizeof(canonical), "%lld", value);
    if (strcmp(canonical, text) != 0) {
        if (!(text[0] == '+' && strcmp(canonical, text + 1) == 0)) {
            return "ARG";
        }
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    *out = (int)value;
    return NULL;
}

const char *parse_word(const char *text, char *out) {
    size_t length = 0;
    size_t index = 0;
    if (text == NULL) {
        return "ARG";
    }
    length = strlen(text);
    if (length == 0 || length >= MAX_WORD) {
        return "ARG";
    }
    for (index = 0; index < length; index += 1) {
        unsigned char ch = (unsigned char)text[index];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            return "ARG";
        }
    }
    memcpy(out, text, length + 1);
    return NULL;
}

static void trim_copy(const char *source, size_t length, char *out, size_t out_size) {
    size_t begin = 0;
    size_t end = length;
    while (begin < end && isspace((unsigned char)source[begin])) {
        begin += 1;
    }
    while (end > begin && isspace((unsigned char)source[end - 1])) {
        end -= 1;
    }
    if (end - begin >= out_size) {
        end = begin + out_size - 1;
    }
    memcpy(out, source + begin, end - begin);
    out[end - begin] = '\0';
}

const char *parse_csv(const char *text, char **out, int *count) {
    char work[1024];
    char piece[128];
    int used = 0;
    size_t start = 0;
    size_t length = 0;
    size_t index = 0;
    if (text == NULL || text[0] == '\0') {
        return "EMPTY";
    }
    length = strlen(text);
    if (length >= sizeof(work)) {
        return "RANGE";
    }
    strcpy(work, text);
    while (true) {
        char *comma = strchr(work + start, ',');
        size_t end = comma == NULL ? strlen(work) : (size_t)(comma - work);
        char candidate[MAX_WORD];
        trim_copy(work + start, end - start, piece, sizeof(piece));
        if (parse_word(piece, candidate) != NULL) {
            return "ARG";
        }
        for (index = 0; index < (size_t)used; index += 1) {
            if (strcmp(out[index], candidate) == 0) {
                break;
            }
        }
        if (index == (size_t)used) {
            size_t ch = 0;
            if (used >= MAX_SYMPTOMS) {
                return "RANGE";
            }
            strcpy(out[used], candidate);
            for (ch = 0; out[used][ch] != '\0'; ch += 1) {
                out[used][ch] = (char)tolower((unsigned char)out[used][ch]);
            }
            used += 1;
        }
        if (comma == NULL) {
            break;
        }
        start = (size_t)(comma - work) + 1;
    }
    if (used == 0) {
        return "EMPTY";
    }
    *count = used;
    return NULL;
}

const char *parse_severity(const char *text, int *out) {
    return parse_int(text, 1, 5, out);
}

const char *parse_cost(const char *text, int *out) {
    return parse_int(text, 0, 1000000, out);
}

const char *parse_case_id(const char *text, char *out) {
    return parse_word(text, out);
}
