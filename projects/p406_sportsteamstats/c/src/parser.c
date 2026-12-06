#include "app.h"

static int is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

int tokenize(const char *line, char *scratch, char **tokens, int max) {
    int count = 0;
    size_t total = 0;
    size_t pos = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len && pos + 1 < SCRATCH_LEN) {
        scratch[pos] = line[i];
        pos += 1;
        i += 1;
    }
    scratch[pos] = '\0';
    total = strlen(scratch);
    pos = 0;
    while (pos < total) {
        while (pos < total && (scratch[pos] == ' ' || scratch[pos] == '\t' ||
                               scratch[pos] == '\r' || scratch[pos] == '\n')) {
            pos += 1;
        }
        if (pos >= total) {
            break;
        }
        if (count >= max) {
            break;
        }
        tokens[count] = &scratch[pos];
        count += 1;
        while (pos < total && scratch[pos] != ' ' && scratch[pos] != '\t' &&
               scratch[pos] != '\r' && scratch[pos] != '\n') {
            pos += 1;
        }
        if (pos < total) {
            scratch[pos] = '\0';
            pos += 1;
        }
    }
    return count;
}

int parse_int(const char *text, long long *out) {
    size_t len = strlen(text);
    size_t start = 0;
    int negative = 0;
    long long value = 0;
    size_t i = 0;
    if (len == 0) {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= len) {
        return 0;
    }
    for (i = start; i < len; i += 1) {
        if (!is_digit_char(text[i])) {
            return 0;
        }
        value = value * 10 + (text[i] - '0');
        if (value > 2147483648LL) {
            return 0;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value > 2147483647LL || value < -2147483648LL) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_positive(const char *text, int *out) {
    long long value = 0;
    if (!parse_int(text, &value) || value <= 0) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_nonneg(const char *text, long long *out) {
    long long value = 0;
    if (!parse_int(text, &value) || value < 0) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_percent(const char *text, long long *out) {
    long long value = 0;
    if (!parse_int(text, &value) || value < 0 || value > 100) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_team(const char *text, char *out) {
    size_t len = strlen(text);
    size_t i = 0;
    if (len == 0 || len > TEAM_MAX) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        if (text[i] == ' ' || text[i] == '\t' || text[i] == '\r' ||
            text[i] == '\n') {
            return 0;
        }
    }
    snprintf(out, TEAM_LEN, "%s", text);
    return 1;
}

int is_field(const char *name) {
    return strcmp(name, "team") == 0 || strcmp(name, "goals") == 0 ||
           strcmp(name, "assists") == 0 || strcmp(name, "shots") == 0 ||
           strcmp(name, "possession") == 0;
}

int is_mutation(const char *name) {
    return strcmp(name, "ADD") == 0 || strcmp(name, "UPDATE") == 0 ||
           strcmp(name, "DELETE") == 0 || strcmp(name, "GOAL") == 0;
}

int is_command(const char *name) {
    return is_mutation(name) || strcmp(name, "QUERY") == 0 ||
           strcmp(name, "TOP") == 0 || strcmp(name, "STATS") == 0 ||
           strcmp(name, "UNDO") == 0;
}
