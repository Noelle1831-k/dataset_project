#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int split_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_signed_int(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '-') {
        start = 1;
        negative = true;
    }
    size_t length = strlen(text);
    if (start >= length || length - start > 15) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < length; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
    }
    *out = negative ? -value : value;
    return true;
}

static ParseResult make_error(const char *code) {
    ParseResult result;
    result.ok = false;
    result.value = 0;
    result.err = code;
    result.text[0] = '\0';
    return result;
}

ParseResult parse_id(const char *text) {
    long long value = 0;
    if (!parse_signed_int(text, &value)) {
        return make_error("ERR ARG");
    }
    if (value < 1 || value > MAX_ID) {
        return make_error("ERR RANGE");
    }
    ParseResult result = make_error("");
    result.ok = true;
    result.value = (int)value;
    return result;
}

ParseResult parse_sev(const char *text) {
    long long value = 0;
    if (!parse_signed_int(text, &value)) {
        return make_error("ERR ARG");
    }
    if (value < 1 || value > 5) {
        return make_error("ERR RANGE");
    }
    ParseResult result = make_error("");
    result.ok = true;
    result.value = (int)value;
    return result;
}

ParseResult parse_risk(const char *text) {
    long long value = 0;
    if (!parse_signed_int(text, &value)) {
        return make_error("ERR ARG");
    }
    if (value < 0 || value > MAX_RISK) {
        return make_error("ERR RANGE");
    }
    ParseResult result = make_error("");
    result.ok = true;
    result.value = (int)value;
    return result;
}

ParseResult parse_state(const char *text) {
    if (strcmp(text, "OPEN") != 0 && strcmp(text, "TRIAGED") != 0 &&
        strcmp(text, "CLOSED") != 0) {
        return make_error("ERR ARG");
    }
    ParseResult result = make_error("");
    result.ok = true;
    snprintf(result.text, sizeof(result.text), "%s", text);
    return result;
}

ParseResult parse_asset(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > ASSET_MAX) {
        return make_error("ERR ARG");
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (!digit && !lower && !upper && ch != '_' && ch != '-') {
            return make_error("ERR ARG");
        }
    }
    ParseResult result = make_error("");
    result.ok = true;
    snprintf(result.text, sizeof(result.text), "%s", text);
    return result;
}

ParseResult parse_filter_state(const char *text) {
    if (strcmp(text, "*") == 0 || strcmp(text, "ANY") == 0) {
        ParseResult result = make_error("");
        result.ok = true;
        snprintf(result.text, sizeof(result.text), "*");
        return result;
    }
    return parse_state(text);
}
