#include "common.h"

typedef enum {
    CMD_REGISTER,
    CMD_ANSWER,
    CMD_INSPECT,
    CMD_FILTER,
    CMD_LEADERBOARD,
    CMD_ROLLBACK,
    CMD_REPORT
} Command;

typedef struct {
    const char *name;
    Command cmd;
    int required_count;
    const char *required[4];
} CommandSpec;

static const CommandSpec SPECS[] = {
    {"REGISTER", CMD_REGISTER, 4, {"id", "mode", "level", "seed"}},
    {"ANSWER", CMD_ANSWER, 3, {"id", "value", "latency"}},
    {"INSPECT", CMD_INSPECT, 1, {"id"}},
    {"FILTER", CMD_FILTER, 3, {"mode", "min_level", "max_level"}},
    {"LEADERBOARD", CMD_LEADERBOARD, 2, {"k", "by"}},
    {"ROLLBACK", CMD_ROLLBACK, 1, {"n"}},
    {"REPORT", CMD_REPORT, 0, {NULL}}
};

static const int SPEC_COUNT = (int)(sizeof(SPECS) / sizeof(SPECS[0]));

static const char *status_text(StatusCode status) {
    switch (status) {
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_BAD_ARG:
            return "ARG";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_DUPLICATE:
            return "DUPLICATE";
        case ST_JOURNAL:
            return "JOURNAL";
        default:
            return "";
    }
}

static const CommandSpec *spec_find(const char *name) {
    for (int i = 0; i < SPEC_COUNT; i++) {
        if (strcmp(SPECS[i].name, name) == 0) {
            return &SPECS[i];
        }
    }
    return NULL;
}

static char *trim_text(char *text) {
    char *start = text;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) {
        end--;
    }
    *end = '\0';
    return start;
}

static bool metric_known(const char *by) {
    return strcmp(by, "ACCURACY") == 0 || strcmp(by, "STREAK") == 0 ||
           strcmp(by, "ATTEMPTS") == 0;
}

static StatusCode dispatch(Command cmd, const ArgList *args, Registry *reg, JournalLog *jrn) {
    char out[320];
    char eid[ID_MAX];
    int64_t level = 0;
    int64_t seed = 0;
    int64_t value = 0;
    int64_t latency = 0;
    int64_t steps = 0;
    int64_t low = 0;
    int64_t high = 0;
    Mode mode = MODE_NOTE;
    StatusCode status = ST_OK;

    if (cmd == CMD_REGISTER) {
        if (lex_decode_id(arg_get(args, "id"), eid, sizeof(eid)) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (dom_parse_mode(arg_get(args, "mode"), &mode) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (lex_decode_int(arg_get(args, "level"), 1, 5, &level) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (lex_decode_int(arg_get(args, "seed"), 0, 9999, &seed) != ST_OK) {
            return ST_BAD_ARG;
        }
        status = ops_register(reg, jrn, eid, mode, level, seed, out, sizeof(out));
    } else if (cmd == CMD_ANSWER) {
        if (lex_decode_id(arg_get(args, "id"), eid, sizeof(eid)) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (lex_decode_int(arg_get(args, "value"), 1, 12, &value) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (lex_decode_int(arg_get(args, "latency"), 0, 60000, &latency) != ST_OK) {
            return ST_BAD_ARG;
        }
        status = ops_answer(reg, jrn, eid, value, latency, out, sizeof(out));
    } else if (cmd == CMD_INSPECT) {
        if (lex_decode_id(arg_get(args, "id"), eid, sizeof(eid)) != ST_OK) {
            return ST_BAD_ARG;
        }
        Exercise *ex = reg_get(reg, eid);
        if (ex == NULL) {
            return ST_NOT_FOUND;
        }
        met_inspect_line(ex, out, sizeof(out));
    } else if (cmd == CMD_FILTER) {
        const char *word = arg_get(args, "mode");
        if (!(strcmp(word, "ALL") == 0 || strcmp(word, "NOTE") == 0 ||
              strcmp(word, "INTERVAL") == 0)) {
            return ST_BAD_ARG;
        }
        if (lex_decode_int(arg_get(args, "min_level"), 1, 5, &low) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (lex_decode_int(arg_get(args, "max_level"), 1, 5, &high) != ST_OK) {
            return ST_BAD_ARG;
        }
        const Exercise *hits[REG_MAX_ITEMS];
        int count = srch_filter(reg, word, low, high, hits, REG_MAX_ITEMS);
        printf("OK FILTER count=%d mode=%s min_level=%" PRId64 " max_level=%" PRId64 "\n",
               count, word, low, high);
        for (int i = 0; i < count; i++) {
            met_item_line(hits[i], out, sizeof(out));
            printf("%s\n", out);
        }
        return ST_OK;
    } else if (cmd == CMD_LEADERBOARD) {
        const char *by = arg_get(args, "by");
        if (!metric_known(by)) {
            return ST_BAD_ARG;
        }
        int64_t k = 0;
        if (lex_decode_int(arg_get(args, "k"), 1, 10, &k) != ST_OK) {
            return ST_BAD_ARG;
        }
        RankRow rows[REG_MAX_ITEMS];
        int count = srch_leaderboard(reg, k, by, rows, REG_MAX_ITEMS);
        printf("OK LEADERBOARD by=%s count=%d\n", by, count);
        for (int i = 0; i < count; i++) {
            met_rank_line((int64_t)i + 1, &rows[i], out, sizeof(out));
            printf("%s\n", out);
        }
        return ST_OK;
    } else if (cmd == CMD_ROLLBACK) {
        if (lex_decode_int(arg_get(args, "n"), 1, 50, &steps) != ST_OK) {
            return ST_BAD_ARG;
        }
        status = ops_rollback(reg, jrn, steps, out, sizeof(out));
    } else {
        met_report_line(reg, out, sizeof(out));
    }

    if (status != ST_OK) {
        return status;
    }
    printf("%s\n", out);
    return ST_OK;
}

int main(void) {
    static Registry reg;
    static JournalLog jrn;
    reg_init(&reg);
    jrn_init(&jrn);

    char line[512];
    char tokens[LEX_MAX_TOKENS][LEX_VAL_MAX];
    bool stop = false;
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        char *text = trim_text(line);
        if (*text == '\0') {
            continue;
        }
        int token_count = 0;
        if (lex_tokenize(text, tokens, LEX_MAX_TOKENS, &token_count) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (token_count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            if (token_count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            printf("OK EXIT\n");
            stop = true;
            continue;
        }
        const CommandSpec *spec = spec_find(tokens[0]);
        if (spec == NULL) {
            printf("ERR UNKNOWN_CMD\n");
            continue;
        }
        ArgList args;
        if (lex_parse_args(&tokens[1], token_count - 1, spec->required, spec->required_count,
                           &args) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        StatusCode status = dispatch(spec->cmd, &args, &reg, &jrn);
        if (status != ST_OK) {
            printf("ERR %s\n", status_text(status));
        }
    }
    return 0;
}
