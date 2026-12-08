#include "common.h"

static bool is_op_token(const char *token) {
    return strcmp(token, "EQ") == 0 || strcmp(token, "NE") == 0 || strcmp(token, "LT") == 0 ||
           strcmp(token, "LE") == 0 || strcmp(token, "GT") == 0 || strcmp(token, "GE") == 0;
}

static void cmd_filter(Registry *reg, char **tokens, int count) {
    if (count != 5) {
        out_err("SYNTAX");
        return;
    }
    const char *kind = tokens[1];
    const char *status = tokens[2];
    const char *op = tokens[3];
    if (!srch_is_kind(kind)) {
        out_err("BAD_KIND");
        return;
    }
    if (strcmp(status, SCOPE_ALL) != 0 && !dom_is_status(status)) {
        out_err("BAD_ARG");
        return;
    }
    if (!is_op_token(op)) {
        out_err("BAD_OP");
        return;
    }
    int64_t target = 0;
    if (!lex_parse_int(tokens[4], VALUE_LIMIT, &target)) {
        out_err("BAD_VALUE");
        return;
    }
    int total = reg_count(reg);
    Record *records = total > 0 ? (Record *)malloc(sizeof(Record) * (size_t)total) : NULL;
    int kept = srch_filter(reg, kind, status, op, target, records, total);
    srch_render_filter(records, kept);
    free(records);
}

static void cmd_leaderboard(Registry *reg, char **tokens, int count) {
    if (count != 3) {
        out_err("SYNTAX");
        return;
    }
    if (!srch_is_kind(tokens[2])) {
        out_err("BAD_KIND");
        return;
    }
    int64_t limit = 0;
    if (!lex_parse_uint(tokens[1], 100, &limit)) {
        out_err("BAD_ARG");
        return;
    }
    int64_t cap = limit < LEADERBOARD_CAP ? limit : LEADERBOARD_CAP;
    Record *records = cap > 0 ? (Record *)malloc(sizeof(Record) * (size_t)cap) : NULL;
    int rows = srch_leaderboard(reg, limit, tokens[2], records, (int)cap);
    srch_render_leaderboard(records, rows);
    free(records);
}

static void cmd_report(Registry *reg, char **tokens, int count) {
    if (count > 2) {
        out_err("SYNTAX");
        return;
    }
    const char *kind = count == 1 ? SCOPE_ALL : tokens[1];
    if (!srch_is_kind(kind)) {
        out_err("BAD_KIND");
        return;
    }
    met_report(reg, kind);
}

static void cmd_inspect(Registry *reg, char **tokens, int count) {
    if (count != 2) {
        out_err("SYNTAX");
        return;
    }
    int64_t rid = 0;
    if (!lex_parse_uint(tokens[1], INT64_C(1000000000), &rid)) {
        out_err("BAD_ARG");
        return;
    }
    met_inspect(reg, rid);
}

static void dispatch(Registry *reg, Journal *journal, char **tokens, int count, bool *stop) {
    char word[32];
    size_t length = strlen(tokens[0]);
    if (length >= sizeof(word)) {
        length = sizeof(word) - 1;
    }
    for (size_t index = 0; index < length; index += 1) {
        word[index] = (char)toupper((unsigned char)tokens[0][index]);
    }
    word[length] = '\0';
    if (strcmp(word, "EXIT") == 0 || strcmp(word, "QUIT") == 0) {
        *stop = true;
    } else if (strcmp(word, "REGISTER") == 0) {
        ops_register(reg, journal, tokens, count);
    } else if (strcmp(word, "UPDATE") == 0) {
        ops_update(reg, journal, tokens, count);
    } else if (strcmp(word, "REMOVE") == 0) {
        ops_remove(reg, journal, tokens, count);
    } else if (strcmp(word, "ROLLBACK") == 0) {
        ops_rollback(reg, journal, tokens, count);
    } else if (strcmp(word, "FILTER") == 0) {
        cmd_filter(reg, tokens, count);
    } else if (strcmp(word, "LEADERBOARD") == 0) {
        cmd_leaderboard(reg, tokens, count);
    } else if (strcmp(word, "REPORT") == 0) {
        cmd_report(reg, tokens, count);
    } else if (strcmp(word, "INSPECT") == 0) {
        cmd_inspect(reg, tokens, count);
    } else {
        out_err("UNKNOWN_CMD");
    }
}

int main(void) {
    static Registry registry;
    static Journal journal;
    char line[BUFFER_LEN];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_MAX];
        int count = lex_tokenize(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        if (count < 0) {
            out_err("SYNTAX");
            continue;
        }
        bool stop = false;
        dispatch(&registry, &journal, tokens, count, &stop);
        if (stop) {
            break;
        }
    }
    return 0;
}
