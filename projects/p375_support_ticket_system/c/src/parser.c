#include "app.h"

static const char *STATE_NAMES[4] = {"OPEN", "PENDING", "RESOLVED", "CLOSED"};

const char *state_name(int index) {
    if (index < 0 || index >= 4) {
        return "OPEN";
    }
    return STATE_NAMES[index];
}

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = cursor;
            count += 1;
        }
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_integer(const char *text, int low, int high, int *out) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    size_t start = 0;
    int negative = 0;
    if (text[0] == '-') {
        negative = 1;
        start = 1;
    }
    size_t length = strlen(text);
    if (start >= length || length - start > 10) {
        return 0;
    }
    long long value = 0;
    size_t i = start;
    while (i < length) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        i += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_code(const char *text, int max_len) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length < 1 || length > (size_t)max_len) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        char ch = text[i];
        int lower = ch >= 'a' && ch <= 'z';
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        int glue = ch == '_' || ch == '-';
        if (!(lower || upper || digit || glue)) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int valid_state(const char *text) {
    int index = 0;
    while (index < 4) {
        if (strcmp(text, STATE_NAMES[index]) == 0) {
            return 1;
        }
        index += 1;
    }
    return 0;
}

int parse_priority(const char *text, int *out) {
    return parse_integer(text, 1, 5, out);
}

int parse_minutes(const char *text, int *out) {
    return parse_integer(text, 0, 1000000, out);
}

int parse_k(const char *text, int *out) {
    return parse_integer(text, 1, 100, out);
}

void make_subject(char **tokens, int argc, int from, char *out) {
    int length = 0;
    int index = from;
    out[0] = '\0';
    if (from >= argc) {
        strcpy(out, "-");
        return;
    }
    while (index < argc && length < MAX_SUBJECT_LEN) {
        const char *word = tokens[index];
        size_t i = 0;
        if (index > from && length < MAX_SUBJECT_LEN) {
            out[length] = '_';
            length += 1;
        }
        while (word[i] != '\0' && length < MAX_SUBJECT_LEN) {
            out[length] = word[i];
            length += 1;
            i += 1;
        }
        index += 1;
    }
    out[length] = '\0';
}

void outcome_init(Outcome *out, int ok) {
    out->ok = ok;
    out->count = 0;
}

void outcome_add(Outcome *out, const char *line) {
    if (out->count < MAX_OUT_LINES) {
        snprintf(out->lines[out->count], MAX_LINE_LEN, "%s", line);
        out->count += 1;
    }
}

void outcome_fail(Outcome *out, const char *code) {
    outcome_init(out, 0);
    outcome_add(out, code);
}
