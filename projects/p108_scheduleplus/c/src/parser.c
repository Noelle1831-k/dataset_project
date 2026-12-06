#include "app.h"

int end_of(const Task *task) {
    return task->start + task->duration;
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = p;
            count += 1;
        }
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return count;
}

bool parse_int(const char *tok, int *out) {
    if (tok == NULL || *tok == '\0') {
        return false;
    }
    int i = 0;
    int sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (tok[i] == '\0') {
        return false;
    }
    long long value = 0;
    bool overflow = false;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (!overflow) {
            value = value * 10 + (ch - '0');
            if (value > 2000000000LL) {
                overflow = true;
            }
        }
        i += 1;
    }
    if (overflow) {
        *out = sign * 2000000000;
    } else {
        *out = (int)(sign * value);
    }
    return true;
}

static bool valid_token(const char *tok, int limit) {
    int len = 0;
    if (tok == NULL || *tok == '\0') {
        return false;
    }
    while (tok[len] != '\0') {
        char ch = tok[len];
        bool alnum = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!alnum && ch != '_' && ch != '-' && ch != '.') {
            return false;
        }
        len += 1;
        if (len > limit) {
            return false;
        }
    }
    return true;
}

bool check_id(const char *tok) {
    return valid_token(tok, MAX_ID_LEN);
}

bool check_title(const char *tok) {
    return valid_token(tok, MAX_TITLE_LEN);
}

bool check_priority(int value) {
    return value >= 1 && value <= 5;
}

bool check_slot(int start, int duration) {
    if (duration < 1) {
        return false;
    }
    if (start < 0 || start >= 1440) {
        return false;
    }
    return start + duration <= 1440;
}

bool check_window(int start, int end) {
    return start >= 0 && end <= 1440 && start < end;
}
