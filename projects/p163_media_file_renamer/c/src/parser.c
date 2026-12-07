#include "app.h"

static const char ID_CHARS[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._-";

int tokenize(char *line, char **out, int max_tokens) {
    int n = 0;
    char *p = line;
    while (*p != '\0' && n < max_tokens) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        out[n] = p;
        n += 1;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return n;
}

void to_upper(char *text) {
    size_t i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
        i += 1;
    }
}

bool parse_int(const char *token, long long *out) {
    size_t pos = 0;
    size_t len = strlen(token);
    if (len == 0) {
        return false;
    }
    if (token[0] == '+' || token[0] == '-') {
        pos = 1;
    }
    if (pos >= len) {
        return false;
    }
    while (pos < len) {
        if (token[pos] < '0' || token[pos] > '9') {
            return false;
        }
        pos += 1;
    }
    *out = atoll(token);
    return true;
}

bool read_int(const char *token, long long low, long long high, long long *out, Reject *err) {
    long long value = 0;
    if (!parse_int(token, &value)) {
        raise_error(err, "ARG");
        return false;
    }
    if (value < low || value > high) {
        raise_error(err, "RANGE");
        return false;
    }
    *out = value;
    return true;
}

bool valid_word(const char *text, size_t limit) {
    size_t len = strlen(text);
    if (len == 0 || len > limit) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        if (strchr(ID_CHARS, text[i]) == NULL) {
            return false;
        }
    }
    return true;
}

bool valid_id(const char *text) {
    return valid_word(text, ID_LIMIT);
}

bool valid_name(const char *text) {
    return valid_word(text, NAME_LIMIT);
}

bool valid_kind(const char *text) {
    return strcmp(text, "IMG") == 0 || strcmp(text, "VID") == 0 || strcmp(text, "AUD") == 0;
}

bool valid_field(const char *text) {
    return strcmp(text, "name") == 0 || strcmp(text, "kind") == 0 || strcmp(text, "dur") == 0 ||
           strcmp(text, "size") == 0 || strcmp(text, "date") == 0;
}

bool check_affix(const char *text, Reject *err) {
    size_t len = strlen(text);
    if (len > AFFIX_LIMIT) {
        raise_error(err, "RANGE");
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        if (strchr(ID_CHARS, text[i]) == NULL) {
            raise_error(err, "ID");
            return false;
        }
    }
    return true;
}

const char *decode_optional(const char *text) {
    if (strcmp(text, "-") == 0) {
        return "";
    }
    return text;
}

bool require_arity(int have, int want, Reject *err) {
    if (have != want) {
        raise_error(err, "ARG");
        return false;
    }
    return true;
}

void raise_error(Reject *err, const char *code) {
    snprintf(err->code, sizeof(err->code), "%s", code);
}
