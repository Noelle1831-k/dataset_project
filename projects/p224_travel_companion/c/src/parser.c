#include "app.h"

static char g_error[8] = "";

void copy_text(char *dst, size_t cap, const char *src) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

int app_error_code(const char *code) {
    copy_text(g_error, sizeof(g_error), code);
    return 0;
}

const char *app_error(void) {
    if (g_error[0] == '\0') {
        return "ARG";
    }
    return g_error;
}

void app_clear_error(void) {
    g_error[0] = '\0';
}

static int is_blank(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *p = line;
    while (p != NULL && *p != '\0') {
        while (*p != '\0' && is_blank(*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return max_tokens;
        }
        tokens[count] = p;
        count += 1;
        while (*p != '\0' && !is_blank(*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return count;
}

static int all_digits(const char *text) {
    size_t i = 0;
    if (text[0] == '\0') {
        return 0;
    }
    for (i = 0; text[i] != '\0'; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
    }
    return 1;
}

int parse_int(const char *token, int lo, int hi, int *out) {
    int sign = 1;
    const char *body = token;
    const char *digits = NULL;
    long long value = 0;
    if (token[0] == '-') {
        sign = -1;
        body = token + 1;
    } else if (token[0] == '+') {
        return app_error_code("ARG");
    }
    if (!all_digits(body)) {
        return app_error_code("ARG");
    }
    digits = body;
    while (digits[0] == '0' && digits[1] != '\0') {
        digits += 1;
    }
    if (strlen(digits) > 12) {
        return app_error_code("ARG");
    }
    value = strtoll(digits, NULL, 10);
    value = (sign < 0) ? -value : value;
    if (value < lo || value > hi) {
        return app_error_code("ARG");
    }
    *out = (int)value;
    return 1;
}

const char *parse_id(const char *token) {
    size_t i = 0;
    size_t len = strlen(token);
    if (len < 1 || len > ID_LIMIT) {
        app_error_code("ID");
        return NULL;
    }
    for (i = 0; i < len; i += 1) {
        char ch = token[i];
        int ok = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') ||
                 (ch >= 'A' && ch <= 'Z') || ch == '_' || ch == '-';
        if (!ok) {
            app_error_code("ID");
            return NULL;
        }
    }
    return token;
}

const char *parse_name(const char *token) {
    size_t i = 0;
    size_t len = strlen(token);
    unsigned char ch = 0;
    if (len < 1 || len > NAME_LIMIT) {
        app_error_code("ARG");
        return NULL;
    }
    for (i = 0; i < len; i += 1) {
        ch = (unsigned char)token[i];
        if (ch < 33 || ch > 126) {
            app_error_code("ARG");
            return NULL;
        }
    }
    return token;
}

static const char *match_word(const char *token, const char *const *words,
                              int count, char *scratch, size_t cap) {
    int i = 0;
    for (i = 0; i < count; i += 1) {
        size_t j = 0;
        const char *word = words[i];
        while (word[j] != '\0') {
            char ch = token[j];
            if (ch >= 'A' && ch <= 'Z') {
                ch = (char)(ch - 'A' + 'a');
            }
            if (ch != word[j]) {
                break;
            }
            j += 1;
        }
        if (word[j] == '\0' && token[j] == '\0') {
            copy_text(scratch, cap, word);
            return scratch;
        }
    }
    app_error_code("ARG");
    return NULL;
}

const char *parse_mode(const char *token) {
    static char scratch[MODE_TEXT];
    static const char *const words[] = {"walk", "bike", "bus", "train", "car", "ferry"};
    return match_word(token, words, 6, scratch, sizeof(scratch));
}

const char *parse_field(const char *token) {
    static char scratch[FIELD_TEXT];
    static const char *const words[] = {"name", "mode", "start", "end", "dist", "cost"};
    return match_word(token, words, 6, scratch, sizeof(scratch));
}

const char *parse_key(const char *token) {
    static char scratch[FIELD_TEXT];
    static const char *const words[] = {"cost", "dist", "dur", "value"};
    return match_word(token, words, 4, scratch, sizeof(scratch));
}

int parse_optional_int(const char *token, int lo, int hi, int *out, int *wild) {
    if (strcmp(token, "*") == 0) {
        *wild = 1;
        *out = 0;
        return 1;
    }
    *wild = 0;
    return parse_int(token, lo, hi, out);
}

int require_args(int argc, int count) {
    if (argc != count) {
        return app_error_code("SYNTAX");
    }
    return 1;
}
