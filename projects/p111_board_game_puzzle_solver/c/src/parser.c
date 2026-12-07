#include "app.h"

int tokenize(char *line, char *toks[], int max_toks) {
    int count = 0;
    char *tok = strtok(line, " \t\r\n");
    while (tok != NULL) {
        if (count < max_toks) {
            toks[count] = tok;
        }
        count += 1;
        tok = strtok(NULL, " \t\r\n");
    }
    if (count > max_toks) {
        return max_toks;
    }
    return count;
}

int parse_int(const char *tok, int *out) {
    int sign = 1;
    int start = 0;
    long long value = 0;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (tok[start] == '\0') {
        return 0;
    }
    while (tok[start] != '\0') {
        char ch = tok[start];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > MAX_ABS) {
            return 0;
        }
        start += 1;
    }
    *out = (int)(sign * value);
    return 1;
}
