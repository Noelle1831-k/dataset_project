#include "app.h"

#include <errno.h>

static long long base_cost(const char *src, const char *dst) {
    if (strcmp(src, "DOCX") == 0 && strcmp(dst, "PDF") == 0) {
        return 40;
    }
    if (strcmp(src, "DOCX") == 0 && strcmp(dst, "TXT") == 0) {
        return 22;
    }
    if (strcmp(src, "DOCX") == 0 && strcmp(dst, "PNG") == 0) {
        return 70;
    }
    if (strcmp(src, "XLSX") == 0 && strcmp(dst, "CSV") == 0) {
        return 18;
    }
    if (strcmp(src, "XLSX") == 0 && strcmp(dst, "PDF") == 0) {
        return 44;
    }
    if (strcmp(src, "CSV") == 0 && strcmp(dst, "XLSX") == 0) {
        return 26;
    }
    if (strcmp(src, "CSV") == 0 && strcmp(dst, "PDF") == 0) {
        return 34;
    }
    if (strcmp(src, "PPTX") == 0 && strcmp(dst, "PDF") == 0) {
        return 52;
    }
    if (strcmp(src, "PPTX") == 0 && strcmp(dst, "PNG") == 0) {
        return 78;
    }
    if (strcmp(src, "PNG") == 0 && strcmp(dst, "JPG") == 0) {
        return 30;
    }
    if (strcmp(src, "PNG") == 0 && strcmp(dst, "PDF") == 0) {
        return 48;
    }
    if (strcmp(src, "JPG") == 0 && strcmp(dst, "PNG") == 0) {
        return 32;
    }
    if (strcmp(src, "JPG") == 0 && strcmp(dst, "PDF") == 0) {
        return 50;
    }
    if (strcmp(src, "PDF") == 0 && strcmp(dst, "DOCX") == 0) {
        return 60;
    }
    if (strcmp(src, "PDF") == 0 && strcmp(dst, "TXT") == 0) {
        return 28;
    }
    if (strcmp(src, "PDF") == 0 && strcmp(dst, "PNG") == 0) {
        return 66;
    }
    if (strcmp(src, "PDF") == 0 && strcmp(dst, "JPG") == 0) {
        return 62;
    }
    return -1;
}

static long long loss_penalty(const char *dst) {
    if (strcmp(dst, "JPG") == 0) {
        return 12;
    }
    if (strcmp(dst, "PNG") == 0) {
        return 6;
    }
    if (strcmp(dst, "TXT") == 0) {
        return 5;
    }
    if (strcmp(dst, "CSV") == 0) {
        return 3;
    }
    return 2;
}

void to_upper_copy(const char *text, char *out, size_t size) {
    size_t index = 0;
    while (text[index] != '\0' && index + 1 < size) {
        char ch = text[index];
        if (ch >= 'a' && ch <= 'z') {
            out[index] = (char)(ch - 'a' + 'A');
        } else {
            out[index] = ch;
        }
        index += 1;
    }
    out[index] = '\0';
}

int tokenize_line(char *text, char **tokens, int max_tokens) {
    int count = 0;
    size_t index = 0;
    size_t length = strlen(text);
    while (index < length) {
        while (index < length && (text[index] == ' ' || text[index] == '\t' ||
                                  text[index] == '\r' || text[index] == '\n')) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = &text[index];
        count += 1;
        while (index < length && text[index] != ' ' && text[index] != '\t' &&
               text[index] != '\r' && text[index] != '\n') {
            index += 1;
        }
        if (index < length) {
            text[index] = '\0';
            index += 1;
        }
    }
    return count;
}

int expect_args(int nargs, int want, const char **err) {
    if (nargs != want) {
        *err = "SYNTAX";
        return -1;
    }
    return 0;
}

bool is_int_token(const char *tok) {
    size_t index = 0;
    size_t start = 0;
    if (tok[0] == '\0') {
        return false;
    }
    if (tok[0] == '+' || tok[0] == '-') {
        start = 1;
    }
    if (tok[start] == '\0') {
        return false;
    }
    index = start;
    while (tok[index] != '\0') {
        if (tok[index] < '0' || tok[index] > '9') {
            return false;
        }
        index += 1;
    }
    return true;
}

int parse_int_token(const char *tok, long long low, long long high, long long *out,
                    const char **err) {
    long long value = 0;
    if (!is_int_token(tok)) {
        *err = "ARG";
        return -1;
    }
    errno = 0;
    value = strtoll(tok, NULL, 10);
    if (errno == ERANGE) {
        *err = "RANGE";
        return -1;
    }
    if (value < low || value > high) {
        *err = "RANGE";
        return -1;
    }
    *out = value;
    return 0;
}

int validate_id(const char *tok, const char **err) {
    size_t index = 0;
    size_t length = strlen(tok);
    if (length < 1 || length > MAX_ID) {
        *err = "ID";
        return -1;
    }
    while (index < length) {
        char ch = tok[index];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' ||
                  ch == '-';
        if (!ok) {
            *err = "ID";
            return -1;
        }
        index += 1;
    }
    return 0;
}

static bool format_known(const char *upper) {
    return strcmp(upper, "DOCX") == 0 || strcmp(upper, "PDF") == 0 ||
           strcmp(upper, "XLSX") == 0 || strcmp(upper, "CSV") == 0 ||
           strcmp(upper, "PPTX") == 0 || strcmp(upper, "PNG") == 0 ||
           strcmp(upper, "JPG") == 0 || strcmp(upper, "TXT") == 0;
}

int parse_format(const char *tok, char *out, const char **err) {
    to_upper_copy(tok, out, 8);
    if (!format_known(out)) {
        *err = "FORMAT";
        return -1;
    }
    return 0;
}

int resolve_conversion(const char *src_tok, const char *dst_tok, char *src_out,
                       char *dst_out, const char **err) {
    if (parse_format(src_tok, src_out, err) != 0) {
        return -1;
    }
    if (parse_format(dst_tok, dst_out, err) != 0) {
        return -1;
    }
    if (strcmp(src_out, dst_out) == 0) {
        *err = "SAME";
        return -1;
    }
    if (base_cost(src_out, dst_out) < 0) {
        *err = "UNSUPPORTED";
        return -1;
    }
    return 0;
}

long long cost_of(const char *src, const char *dst, long long nbytes, long long pages) {
    long long base = base_cost(src, dst);
    long long size_part = nbytes / 4096;
    long long page_part = pages * 7;
    return base + size_part + page_part;
}

long long quality_of(const char *dst, long long nbytes) {
    long long penalty = loss_penalty(dst);
    long long score = 0;
    if (nbytes > 5000000) {
        penalty += 4;
    }
    score = 100 - penalty;
    return score < 0 ? 0 : score;
}
