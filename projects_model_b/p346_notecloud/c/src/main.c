#include "common.h"

static void strip_line(char *text) {
    size_t len = strlen(text);
    size_t start = 0;
    while (text[start] != '\0' && isspace((unsigned char)text[start])) {
        start++;
    }
    if (start > 0) {
        memmove(text, text + start, len - start + 1);
        len -= start;
    }
    while (len > 0 && isspace((unsigned char)text[len - 1])) {
        text[--len] = '\0';
    }
}

static int dispatch(const char *cmd, const Params *params, Registry *reg,
                    Journal *journal, Output *out, char *err) {
    if (strcmp(cmd, "REGISTER") == 0) {
        return ops_register(reg, journal, params, out, err);
    }
    if (strcmp(cmd, "ADD") == 0) {
        return ops_add(reg, journal, params, out, err);
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        return ops_update(reg, journal, params, out, err);
    }
    if (strcmp(cmd, "REMOVE") == 0) {
        return ops_remove(reg, journal, params, out, err);
    }
    if (strcmp(cmd, "ROLLBACK") == 0) {
        return ops_rollback(reg, journal, params, out, err);
    }
    if (strcmp(cmd, "FILTER") == 0) {
        return srch_filter(reg, params, out, err);
    }
    if (strcmp(cmd, "REPORT") == 0) {
        return met_report(reg, params, out, err);
    }
    strcpy(err, "UNKNOWN_CMD");
    return -1;
}

int main(void) {
    static Registry reg;
    static Journal journal;
    static Output out;
    char raw[NC_LINE_MAX];
    char err[NC_TAG_MAX];
    bool stopped = false;
    reg_init(&reg);
    jrn_init(&journal);
    while (!stopped && fgets(raw, sizeof(raw), stdin) != NULL) {
        char cmd[NC_KEY_MAX];
        Params params;
        int produced;
        strip_line(raw);
        if (raw[0] == '\0') {
            continue;
        }
        out.count = 0;
        if (lex_tokenize(raw, cmd, sizeof(cmd), &params, err) != 0) {
            printf("ERR %s\n", err);
            continue;
        }
        if (strcmp(cmd, "EXIT") == 0 || strcmp(cmd, "QUIT") == 0) {
            if (params.count > 0) {
                printf("ERR ARGS\n");
            } else {
                stopped = true;
            }
            continue;
        }
        produced = dispatch(cmd, &params, &reg, &journal, &out, err);
        if (produced != 0) {
            printf("ERR %s\n", err);
            continue;
        }
        {
            int i;
            for (i = 0; i < out.count; i++) {
                printf("%s\n", out.rows[i]);
            }
        }
    }
    return 0;
}
