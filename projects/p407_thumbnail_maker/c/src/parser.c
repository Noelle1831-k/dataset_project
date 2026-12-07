#include "app.h"
#include <ctype.h>

int split_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    size_t index = 0;
    size_t length = strlen(line);
    while (index < length && count < max_tokens) {
        while (index < length && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        size_t used = 0;
        while (index < length && !isspace((unsigned char)line[index])) {
            if (used + 1 < TOKEN_MAX) {
                tokens[count][used] = line[index];
                used += 1;
            }
            index += 1;
        }
        tokens[count][used] = '\0';
        count += 1;
    }
    return count;
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 15) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = text[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool parse_uint(const char *text, int low, int high, int *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    long long number = 0;
    for (size_t i = 0; text[i] != '\0'; ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > 100000000LL) {
            return false;
        }
    }
    if (number < low || number > high) {
        return false;
    }
    *value = (int)number;
    return true;
}

static int hex_digit(char ch) {
    if (ch >= '0' && ch <= '9') {
        return ch - '0';
    }
    if (ch >= 'a' && ch <= 'f') {
        return ch - 'a' + 10;
    }
    return ch - 'A' + 10;
}

static int hex_pair(const char *text, int start) {
    return hex_digit(text[start]) * 16 + hex_digit(text[start + 1]);
}

bool parse_color(const char *text, Color *color) {
    if (strlen(text) != 7 || text[0] != '#') {
        return false;
    }
    for (int i = 1; i < 7; ++i) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'f';
        bool upper = ch >= 'A' && ch <= 'F';
        if (!digit && !lower && !upper) {
            return false;
        }
    }
    color->r = hex_pair(text, 1);
    color->g = hex_pair(text, 3);
    color->b = hex_pair(text, 5);
    return true;
}

int parse_kind(const char *text) {
    if (strcmp(text, "text") == 0) {
        return KIND_TEXT;
    }
    if (strcmp(text, "shape") == 0) {
        return KIND_SHAPE;
    }
    return KIND_INVALID;
}

int parse_format(const char *text) {
    if (strcmp(text, "png") == 0) {
        return FMT_PNG;
    }
    if (strcmp(text, "jpg") == 0) {
        return FMT_JPG;
    }
    if (strcmp(text, "webp") == 0) {
        return FMT_WEBP;
    }
    return FMT_NONE;
}

int parse_filter(const char *text) {
    if (strcmp(text, "grayscale") == 0) {
        return FILTER_GRAYSCALE;
    }
    if (strcmp(text, "warm") == 0) {
        return FILTER_WARM;
    }
    if (strcmp(text, "cool") == 0) {
        return FILTER_COOL;
    }
    if (strcmp(text, "bright") == 0) {
        return FILTER_BRIGHT;
    }
    if (strcmp(text, "contrast") == 0) {
        return FILTER_CONTRAST;
    }
    if (strcmp(text, "vintage") == 0) {
        return FILTER_VINTAGE;
    }
    return FILTER_INVALID;
}

bool parse_label(const char *text, char *label, int *label_len) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (text[i] < 33 || text[i] > 126) {
            return false;
        }
    }
    memcpy(label, text, length);
    label[length] = '\0';
    *label_len = (int)length;
    return true;
}

const char *format_name(int fmt) {
    if (fmt == FMT_PNG) {
        return "png";
    }
    if (fmt == FMT_JPG) {
        return "jpg";
    }
    if (fmt == FMT_WEBP) {
        return "webp";
    }
    return "none";
}

const char *filter_name(int filter) {
    if (filter == FILTER_GRAYSCALE) {
        return "grayscale";
    }
    if (filter == FILTER_WARM) {
        return "warm";
    }
    if (filter == FILTER_COOL) {
        return "cool";
    }
    if (filter == FILTER_BRIGHT) {
        return "bright";
    }
    if (filter == FILTER_CONTRAST) {
        return "contrast";
    }
    return "vintage";
}
