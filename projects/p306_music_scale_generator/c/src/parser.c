#include "app.h"

static const char *NOTE_NAMES[12] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

int split_tokens(const char *line, char tokens[][TOKEN_LEN]) {
    int count = 0;
    int length = 0;
    size_t index = 0;
    while (true) {
        char ch = line[index];
        bool is_sep = (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
                       ch == '\v' || ch == '\f' || ch == '\0');
        if (is_sep) {
            if (length > 0 && count < MAX_TOKENS) {
                tokens[count][length] = '\0';
                count += 1;
            }
            length = 0;
            if (ch == '\0') {
                break;
            }
        } else {
            if (length < TOKEN_LEN - 1) {
                tokens[count][length] = ch;
                length += 1;
            }
        }
        index += 1;
    }
    return count;
}

bool parse_int(const char *token, long long *out) {
    size_t length = strlen(token);
    if (length == 0) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        index = 1;
    } else if (token[0] == '+') {
        index = 1;
    }
    if (index >= length) {
        return false;
    }
    if ((int)(length - index) > INT_MAX_DIGITS) {
        return false;
    }
    long long value = 0;
    while (index < length) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        index += 1;
    }
    *out = (long long)sign * value;
    return true;
}

bool valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < ID_MIN_LEN || length > ID_MAX_LEN) {
        return false;
    }
    char first = token[0];
    if (first < 'a' || first > 'z') {
        return false;
    }
    size_t index = 1;
    while (index < length) {
        char ch = token[index];
        if (ch >= 'a' && ch <= 'z') {
            index += 1;
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            index += 1;
            continue;
        }
        if (ch == '_') {
            index += 1;
            continue;
        }
        return false;
    }
    return true;
}

bool parse_pattern(const char *token, int *out, int *degrees) {
    size_t length = strlen(token);
    if (length == 0) {
        return false;
    }
    if (length >= PATTERN_MAX_DEGREES * 10) {
        return false;
    }
    char segments[13][16];
    int seg_count = 0;
    int seg_len = 0;
    size_t index = 0;
    while (true) {
        char ch = token[index];
        if (ch == ',' || ch == '\0') {
            if (seg_count >= 13 || seg_len >= 16) {
                return false;
            }
            segments[seg_count][seg_len] = '\0';
            seg_count += 1;
            seg_len = 0;
            if (ch == '\0') {
                break;
            }
        } else {
            if (seg_len >= 15) {
                return false;
            }
            segments[seg_count][seg_len] = ch;
            seg_len += 1;
        }
        index += 1;
    }
    if (seg_count > PATTERN_MAX_DEGREES) {
        return false;
    }
    int previous = OFFSET_MIN - 1;
    for (int pos = 0; pos < seg_count; pos += 1) {
        long long value = 0;
        if (!parse_int(segments[pos], &value)) {
            return false;
        }
        if (value < OFFSET_MIN || value > OFFSET_MAX) {
            return false;
        }
        if (pos == 0 && value != OFFSET_MIN) {
            return false;
        }
        if ((int)value <= previous) {
            return false;
        }
        previous = (int)value;
        out[pos] = (int)value;
    }
    *degrees = seg_count;
    return true;
}

void note_name(int midi, char *out, size_t out_size) {
    int pitch = midi % 12;
    int octave = midi / 12 - 1;
    snprintf(out, out_size, "%s%d", NOTE_NAMES[pitch], octave);
}
