#include "app.h"

static char g_error[8] = "ARG";

void set_error(const char *code) {
    snprintf(g_error, sizeof(g_error), "%s", code);
}

const char *get_error(void) {
    return g_error;
}

int split_line(const char *line, char words[][MAX_TOKEN], int max_words) {
    int count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r'
               || line[i] == '\n') {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        size_t start = i;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t'
               && line[i] != '\r' && line[i] != '\n') {
            i += 1;
        }
        if (count >= max_words) {
            break;
        }
        size_t length = i - start;
        if (length >= MAX_TOKEN) {
            length = MAX_TOKEN - 1;
        }
        memcpy(words[count], line + start, length);
        words[count][length] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int(const char *token, int low, int high, int *out) {
    if (token == NULL || token[0] == '\0') {
        set_error("ARG");
        return false;
    }
    size_t i = 0;
    bool negative = false;
    if (token[i] == '+' || token[i] == '-') {
        negative = token[i] == '-';
        i += 1;
    }
    if (token[i] == '\0') {
        set_error("ARG");
        return false;
    }
    long long value = 0;
    while (token[i] != '\0') {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            set_error("ARG");
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            value = 1000000000001LL;
        }
        i += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        set_error("RANGE");
        return false;
    }
    *out = (int)value;
    return true;
}

bool valid_token(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length < 1 || length > 24) {
        return false;
    }
    size_t i = 0;
    while (i < length) {
        char ch = token[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_' || ch == '-')) {
            return false;
        }
        i += 1;
    }
    return true;
}

void normalize_upper(const char *input, char *output) {
    size_t i = 0;
    while (input[i] != '\0' && i + 1 < MAX_TOKEN) {
        char ch = input[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        output[i] = ch;
        i += 1;
    }
    output[i] = '\0';
}

bool parse_role(const char *token, char *output) {
    normalize_upper(token, output);
    if (strcmp(output, "DEV") != 0 && strcmp(output, "OPS") != 0
        && strcmp(output, "SALES") != 0 && strcmp(output, "HR") != 0) {
        set_error("ROLE");
        return false;
    }
    return true;
}

bool parse_task(const char *token, char *output) {
    normalize_upper(token, output);
    if (strcmp(output, "IDLE") != 0 && strcmp(output, "DEV") != 0
        && strcmp(output, "OPS") != 0 && strcmp(output, "SALES") != 0
        && strcmp(output, "SUPPORT") != 0 && strcmp(output, "HR") != 0) {
        set_error("TASK");
        return false;
    }
    return true;
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int task_bonus(const char *task) {
    if (strcmp(task, "DEV") == 0) {
        return 5;
    }
    if (strcmp(task, "OPS") == 0) {
        return 3;
    }
    if (strcmp(task, "SALES") == 0) {
        return 4;
    }
    if (strcmp(task, "SUPPORT") == 0) {
        return 2;
    }
    if (strcmp(task, "HR") == 0) {
        return 1;
    }
    return 0;
}
