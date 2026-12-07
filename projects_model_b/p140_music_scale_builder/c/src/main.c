#include "common.h"

static void emit(const char *text) {
    fputs(text, stdout);
    size_t length = strlen(text);
    if (length == 0 || text[length - 1] != '\n') {
        fputc('\n', stdout);
    }
}

static void run_filter(Registry *registry, const LexFields *fields, char *out, size_t cap) {
    static const char *const optional[] = {"id", "min", "max"};
    if (!lex_require_keys(fields, NULL, 0, optional, 3)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    const char *sid = lex_field(fields, "id");
    if (!lex_valid_token(sid, 16, "")) {
        snprintf(out, cap, "ERR BAD_VALUE");
        return;
    }
    const char *low_text = lex_field(fields, "min");
    const char *high_text = lex_field(fields, "max");
    if (low_text == NULL) {
        low_text = "0";
    }
    if (high_text == NULL) {
        high_text = "127";
    }
    int64_t low = 0;
    int64_t high = 0;
    if (!lex_bounded(low_text, 0, 127, &low) || !lex_bounded(high_text, 0, 127, &high)
        || low > high) {
        snprintf(out, cap, "ERR BAD_VALUE");
        return;
    }
    DomScale *scale = reg_get(registry, sid);
    if (scale == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND id=%s", sid);
        return;
    }
    int hits[DOM_MAX_PITCHES];
    int count = srch_filter(scale, (int)low, (int)high, hits, DOM_MAX_PITCHES);
    char pitches[512];
    srch_format(hits, count, pitches, sizeof(pitches));
    snprintf(out, cap, "FILTER id=%s count=%d pitches=%s", sid, count, pitches);
}

static void run_report(Registry *registry, const LexFields *fields, char *out, size_t cap) {
    static const char *const required[] = {"id"};
    if (!lex_require_keys(fields, required, 1, NULL, 0)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    const char *sid = lex_field(fields, "id");
    if (!lex_valid_token(sid, 16, "")) {
        snprintf(out, cap, "ERR BAD_VALUE");
        return;
    }
    DomScale *scale = reg_get(registry, sid);
    if (scale == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND id=%s", sid);
        return;
    }
    if (scale->count == 0) {
        snprintf(out, cap, "ERR EMPTY id=%s", sid);
        return;
    }
    met_report(scale, out, cap);
}

static void run_leaderboard(Registry *registry, const LexFields *fields, char *out, size_t cap) {
    static const char *const optional[] = {"limit"};
    if (!lex_require_keys(fields, NULL, 0, optional, 1)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    const char *limit_text = lex_field(fields, "limit");
    if (limit_text == NULL) {
        limit_text = "5";
    }
    int64_t limit = 0;
    if (!lex_bounded(limit_text, 1, 50, &limit)) {
        snprintf(out, cap, "ERR BAD_VALUE");
        return;
    }
    DomScale *values[REG_MAX_SCALES];
    int count = reg_values(registry, values, REG_MAX_SCALES);
    srch_leaderboard(values, count, (int)limit, out, cap);
}

static void run_inspect(Registry *registry, const LexFields *fields, char *out, size_t cap) {
    static const char *const required[] = {"id"};
    if (!lex_require_keys(fields, required, 1, NULL, 0)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    const char *sid = lex_field(fields, "id");
    if (!lex_valid_token(sid, 16, "")) {
        snprintf(out, cap, "ERR BAD_VALUE");
        return;
    }
    DomScale *scale = reg_get(registry, sid);
    if (scale == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND id=%s", sid);
        return;
    }
    met_inspect(scale, out, cap);
}

static int dispatch(OpsEngine *ops, const char *command, char tokens[][LEX_TOKEN_LEN],
                    int count, char *out, size_t cap) {
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        out[0] = '\0';
        return 1;
    }
    bool mutation = strcmp(command, "DEFINE") == 0 || strcmp(command, "ADD") == 0
        || strcmp(command, "REMOVE") == 0 || strcmp(command, "ROLLBACK") == 0;
    bool query = strcmp(command, "FILTER") == 0 || strcmp(command, "REPORT") == 0
        || strcmp(command, "LEADERBOARD") == 0 || strcmp(command, "INSPECT") == 0;
    if (!mutation && !query) {
        char lower[LEX_TOKEN_LEN];
        strcpy(lower, command);
        for (size_t i = 0; lower[i] != '\0'; i++) {
            lower[i] = (char)tolower((unsigned char)lower[i]);
        }
        snprintf(out, cap, "ERR BAD_COMMAND cmd=%s", lower);
        return 0;
    }
    LexFields fields;
    if (!lex_split_fields(&tokens[1], count - 1, &fields)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return 0;
    }
    if (strcmp(command, "DEFINE") == 0) {
        ops_define(ops, &fields, out, cap);
    } else if (strcmp(command, "ADD") == 0) {
        ops_add(ops, &fields, out, cap);
    } else if (strcmp(command, "REMOVE") == 0) {
        ops_remove(ops, &fields, out, cap);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(ops, &fields, out, cap);
    } else if (strcmp(command, "FILTER") == 0) {
        run_filter(ops->registry, &fields, out, cap);
    } else if (strcmp(command, "REPORT") == 0) {
        run_report(ops->registry, &fields, out, cap);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        run_leaderboard(ops->registry, &fields, out, cap);
    } else {
        run_inspect(ops->registry, &fields, out, cap);
    }
    return 0;
}

int main(void) {
    Registry registry;
    Journal journal;
    OpsEngine ops;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&ops, &registry, &journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        char tokens[LEX_MAX_TOKENS][LEX_TOKEN_LEN];
        int count = lex_tokenize(line, tokens, LEX_MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char upper[LEX_TOKEN_LEN];
        strcpy(upper, tokens[0]);
        for (size_t i = 0; upper[i] != '\0'; i++) {
            upper[i] = (char)toupper((unsigned char)upper[i]);
        }
        char out[8192];
        out[0] = '\0';
        int stop = dispatch(&ops, upper, tokens, count, out, sizeof(out));
        if (out[0] != '\0') {
            emit(out);
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    return 0;
}
