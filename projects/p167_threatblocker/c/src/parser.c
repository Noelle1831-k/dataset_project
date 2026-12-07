#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

static char lower_char(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return (char)(ch - 'A' + 'a');
    }
    return ch;
}

void trim_copy(const char *src, char *dst, int cap) {
    int len = (int)strlen(src);
    int start = 0;
    while (start < len && is_space_char(src[start])) {
        start += 1;
    }
    int end = len;
    while (end > start && is_space_char(src[end - 1])) {
        end -= 1;
    }
    int span = end - start;
    if (span >= cap) {
        span = cap - 1;
    }
    int index = 0;
    while (index < span) {
        dst[index] = src[start + index];
        index += 1;
    }
    dst[span] = '\0';
}

int split_tokens(const char *line, char *work, int work_cap, char *tokens[], int max_tokens) {
    trim_copy(line, work, work_cap);
    int count = 0;
    int index = 0;
    while (work[index] != '\0') {
        while (work[index] != '\0' && is_space_char(work[index])) {
            work[index] = '\0';
            index += 1;
        }
        if (work[index] == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = &work[index];
        count += 1;
        while (work[index] != '\0' && !is_space_char(work[index])) {
            index += 1;
        }
    }
    return count;
}

bool equals_ci(const char *left, const char *right) {
    int index = 0;
    while (left[index] != '\0' && right[index] != '\0') {
        if (lower_char(left[index]) != lower_char(right[index])) {
            return false;
        }
        index += 1;
    }
    return left[index] == '\0' && right[index] == '\0';
}

bool parse_int(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int index = 0;
    if (text[0] == '+' || text[0] == '-') {
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long value = 0;
    int pos = index;
    while (text[pos] != '\0') {
        if (text[pos] < '0' || text[pos] > '9') {
            return false;
        }
        value = value * 10 + (text[pos] - '0');
        if (value > 1000000000000000000LL) {
            return false;
        }
        pos += 1;
    }
    if (text[0] == '-') {
        value = -value;
    }
    *out = value;
    return true;
}

bool parse_uint(const char *text, int *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value < 0 || value > 2147483647LL) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_positive(const char *text, int *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value <= 0 || value > 2147483647LL) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_name(const char *text, char *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int len = (int)strlen(text);
    if (len > 24) {
        return false;
    }
    int index = 0;
    while (index < len) {
        char ch = text[index];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-' || ch == '.';
        if (!ok) {
            return false;
        }
        index += 1;
    }
    index = 0;
    while (index <= len) {
        out[index] = text[index];
        index += 1;
    }
    return true;
}

bool in_range(const char *text, int low, int high, int *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_payload(const char *text, int *cats, int *hits, int *count) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int total = 0;
    int index = 0;
    while (true) {
        char segment[64];
        int seg_len = 0;
        while (text[index] != '\0' && text[index] != ',') {
            if (seg_len >= 60) {
                return false;
            }
            segment[seg_len] = text[index];
            seg_len += 1;
            index += 1;
        }
        segment[seg_len] = '\0';
        char *colon = strchr(segment, ':');
        if (colon == NULL) {
            return false;
        }
        if (strchr(colon + 1, ':') != NULL) {
            return false;
        }
        *colon = '\0';
        int cat = 0;
        int hit_value = 0;
        if (!in_range(segment, 1, 5, &cat)) {
            return false;
        }
        if (!parse_uint(colon + 1, &hit_value)) {
            return false;
        }
        if (total >= 8) {
            return false;
        }
        cats[total] = cat;
        hits[total] = hit_value;
        total += 1;
        if (text[index] == ',') {
            index += 1;
            continue;
        }
        break;
    }
    *count = total;
    return total >= 1 && total <= 8;
}
