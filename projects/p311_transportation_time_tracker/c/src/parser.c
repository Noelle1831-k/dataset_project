#include "app.h"

#include <ctype.h>

const char *err_name(int code) {
    if (code == ERR_ARGS) {
        return "ARGS";
    }
    if (code == ERR_RANGE) {
        return "RANGE";
    }
    if (code == ERR_MODE) {
        return "MODE";
    }
    return "OK";
}

int split_tokens(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = p;
        count += 1;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return count;
}

int parse_id(const char *tok, char *out) {
    int len = 0;
    if (tok == NULL) {
        return ERR_ARGS;
    }
    while (tok[len] != '\0') {
        len += 1;
    }
    if (len == 0 || len > 16) {
        return ERR_ARGS;
    }
    for (int i = 0; i < len; i += 1) {
        char ch = tok[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return ERR_ARGS;
        }
    }
    memcpy(out, tok, (size_t)len);
    out[len] = '\0';
    return ERR_NONE;
}

int parse_int(const char *tok, int lo, int hi, int *out) {
    int pos = 0;
    if (tok == NULL || tok[0] == '\0') {
        return ERR_ARGS;
    }
    if (tok[0] == '-' || tok[0] == '+') {
        if (tok[0] == '-') {
            return ERR_RANGE;
        }
        pos = 1;
    }
    if (tok[pos] == '\0') {
        return ERR_ARGS;
    }
    long long val = 0;
    while (tok[pos] != '\0') {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return ERR_ARGS;
        }
        val = val * 10 + (long long)(ch - '0');
        if (val > (long long)hi) {
            return ERR_RANGE;
        }
        pos += 1;
    }
    if (val < (long long)lo) {
        return ERR_RANGE;
    }
    *out = (int)val;
    return ERR_NONE;
}

int parse_mode(const char *tok, char *out) {
    const char *modes[4] = {"walk", "bike", "drive", "transit"};
    if (tok == NULL) {
        return ERR_MODE;
    }
    for (int i = 0; i < 4; i += 1) {
        if (strcmp(tok, modes[i]) == 0) {
            strcpy(out, modes[i]);
            return ERR_NONE;
        }
    }
    return ERR_MODE;
}

int mode_or_all(const char *tok, char *out) {
    if (tok != NULL && strcmp(tok, "ALL") == 0) {
        strcpy(out, "ALL");
        return ERR_NONE;
    }
    return parse_mode(tok, out);
}

void cmd_word(const char *tok, char *out) {
    int i = 0;
    if (tok == NULL) {
        out[0] = '\0';
        return;
    }
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = (char)(ch - 32);
        } else {
            out[i] = ch;
        }
        i += 1;
    }
    out[i] = '\0';
}
