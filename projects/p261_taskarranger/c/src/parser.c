#include "app.h"

static const char *const kCategories[4] = {"WORK", "PERSONAL", "STUDY", "HOME"};

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\f' || ch == '\v';
}

static bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool is_alpha_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

const char *category_name(int index) {
    if (index < 0 || index >= 4) {
        return NULL;
    }
    return kCategories[index];
}

int category_index(const char *name) {
    int index = 0;
    for (index = 0; index < 4; index += 1) {
        if (strcmp(name, kCategories[index]) == 0) {
            return index;
        }
    }
    return -1;
}

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    size_t at = 0;
    while (line[at] != '\0' && count < max_tokens) {
        if (is_space_char(line[at])) {
            at += 1;
            continue;
        }
        int length = 0;
        while (line[at] != '\0' && !is_space_char(line[at]) && length < MAX_TOKEN - 1) {
            tokens[count][length] = line[at];
            length += 1;
            at += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
        while (line[at] != '\0' && !is_space_char(line[at])) {
            at += 1;
        }
    }
    return count;
}

void copy_text(char *dst, size_t size, const char *src) {
    if (size == 0) {
        return;
    }
    snprintf(dst, size, "%s", src);
}

bool parse_int(const char *token, int *value) {
    size_t at = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        at = 1;
    }
    size_t digits = strlen(token) - at;
    if (digits == 0 || digits > 7) {
        return false;
    }
    int parsed = 0;
    while (token[at] != '\0') {
        if (!is_digit_char(token[at])) {
            return false;
        }
        parsed = parsed * 10 + (token[at] - '0');
        at += 1;
    }
    *value = sign * parsed;
    return true;
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        if (is_alpha_char(ch) || is_digit_char(ch) || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_title(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_TITLE) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        if (is_alpha_char(ch) || is_digit_char(ch) || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_category(const char *text) {
    return category_index(text) >= 0;
}

bool valid_priority(int value) {
    return value >= 1 && value <= MAX_PRIORITY;
}

bool valid_duration(int value) {
    if (value < SLOT_STEP || value > MAX_DURATION) {
        return false;
    }
    return value % SLOT_STEP == 0;
}

bool valid_start(int value) {
    if (value == -1) {
        return true;
    }
    if (value < 0 || value > DAY_MINUTES) {
        return false;
    }
    return value % SLOT_STEP == 0;
}

bool valid_span(int start, int duration) {
    if (start == -1) {
        return true;
    }
    return start + duration <= DAY_MINUTES;
}
