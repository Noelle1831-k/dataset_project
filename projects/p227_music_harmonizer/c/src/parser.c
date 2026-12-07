#include "app.h"

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' ||
           ch == '\f';
}

static int is_letter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static int is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

int tokenize_line(char *line, char tokens[][TOKEN_SIZE], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        char *start = cursor;
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        int length = (int)(cursor - start);
        if (length >= TOKEN_SIZE) {
            length = TOKEN_SIZE - 1;
        }
        memcpy(tokens[count], start, (size_t)length);
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int index = 0;
    long long sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    long long magnitude = 0;
    while (text[index] != '\0') {
        if (!is_digit(text[index])) {
            return 0;
        }
        magnitude = magnitude * 10 + (text[index] - '0');
        if (magnitude > 1000000) {
            return 0;
        }
        index += 1;
    }
    *value = (int)(sign * magnitude);
    return 1;
}

int valid_id(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 24) {
        return 0;
    }
    if (!is_letter(text[0])) {
        return 0;
    }
    size_t index = 1;
    while (index < length) {
        char ch = text[index];
        if (!(is_letter(ch) || is_digit(ch) || ch == '_' || ch == '-')) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parse_root(const char *text) {
    static const char *names[] = {
        "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    int index = 0;
    while (index < 12) {
        if (strcmp(text, names[index]) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int parse_mode(const char *text) {
    if (strcmp(text, "MAJOR") == 0) {
        return 0;
    }
    if (strcmp(text, "MINOR") == 0) {
        return 1;
    }
    return -1;
}

int parse_style(const char *text) {
    if (strcmp(text, "THIRD") == 0) {
        return 0;
    }
    if (strcmp(text, "FIFTH") == 0) {
        return 1;
    }
    if (strcmp(text, "SIXTH") == 0) {
        return 2;
    }
    if (strcmp(text, "OCTAVE") == 0) {
        return 3;
    }
    return -1;
}

int parse_field(const char *text) {
    if (strcmp(text, "TEMPO") == 0) {
        return 0;
    }
    if (strcmp(text, "LEVEL") == 0) {
        return 1;
    }
    if (strcmp(text, "ROOT") == 0) {
        return 2;
    }
    if (strcmp(text, "MODE") == 0) {
        return 3;
    }
    return -1;
}

const char *root_name(int root) {
    static const char *names[] = {
        "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    return names[root];
}

const char *mode_name(int mode) {
    return mode == 0 ? "MAJOR" : "MINOR";
}

const char *style_name(int style) {
    static const char *names[] = {"THIRD", "FIFTH", "SIXTH", "OCTAVE"};
    return names[style];
}

const char *field_name(int field) {
    static const char *names[] = {"TEMPO", "LEVEL", "ROOT", "MODE"};
    return names[field];
}

int in_scale(int pitch, int root, int mode) {
    static const int major[] = {0, 2, 4, 5, 7, 9, 11};
    static const int minor[] = {0, 2, 3, 5, 7, 8, 10};
    const int *steps = mode == 0 ? major : minor;
    int index = 0;
    while (index < 7) {
        if ((root + steps[index]) % 12 == pitch % 12) {
            return 1;
        }
        index += 1;
    }
    return 0;
}
