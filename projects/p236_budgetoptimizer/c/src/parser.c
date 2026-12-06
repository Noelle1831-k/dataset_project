#include "app.h"

int split_line(char *line, char *toks[], int max_toks) {
    int count = 0;
    char *save = NULL;
    char *tok = strtok_r(line, " \t\r\n", &save);
    while (tok != NULL) {
        if (count < max_toks) {
            toks[count] = tok;
            count += 1;
        }
        tok = strtok_r(NULL, " \t\r\n", &save);
    }
    return count;
}

int is_int_token(const char *tok) {
    size_t start = 0;
    size_t len = strlen(tok);
    size_t i = 0;
    if (len == 0) {
        return 0;
    }
    if (tok[0] == '-') {
        start = 1;
    }
    if (start >= len) {
        return 0;
    }
    for (i = start; i < len; i += 1) {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
    }
    if (len - start > 1 && tok[start] == '0') {
        return 0;
    }
    return (len - start) < 20;
}

int to_cents(const char *tok, long long *out) {
    if (!is_int_token(tok)) {
        return 0;
    }
    *out = strtoll(tok, NULL, 10);
    return 1;
}

int valid_cat(const char *cat) {
    size_t i = 0;
    size_t len = strlen(cat);
    if (len == 0 || len > 16) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        char ch = cat[i];
        int lower = ch >= 'a' && ch <= 'z';
        int digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int valid_id(const char *ident) {
    size_t i = 0;
    size_t len = strlen(ident);
    if (len == 0 || len > 12) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        char ch = ident[i];
        int lower = ch >= 'a' && ch <= 'z';
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '-' && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int is_command(const char *cmd) {
    const char *names[] = {
        "INCOME", "EXPENSE", "DEL", "SETGOAL", "LIST",
        "REPORT", "OPTIMIZE", "SUGGEST", "UNDO", "STATS"
    };
    int i = 0;
    for (i = 0; i < 10; i += 1) {
        if (strcmp(cmd, names[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int arity_bad(const char *cmd, int count) {
    if (strcmp(cmd, "INCOME") == 0) {
        return count != 3;
    } else if (strcmp(cmd, "EXPENSE") == 0) {
        return count != 4;
    } else if (strcmp(cmd, "DEL") == 0) {
        return count != 2;
    } else if (strcmp(cmd, "SETGOAL") == 0) {
        return count != 3;
    } else if (strcmp(cmd, "OPTIMIZE") == 0) {
        return count != 2;
    } else if (strcmp(cmd, "SUGGEST") == 0) {
        return count != 2;
    }
    return count > 2;
}
