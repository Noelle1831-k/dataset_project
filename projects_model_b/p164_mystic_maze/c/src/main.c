#include "common.h"

static const char *const FILTER_KEYS[] = {"kind", "min_score"};
static const char *const SCORE_KEYS[] = {"top"};
static const char *const ROLLBACK_KEYS[] = {"steps"};

static StatusCode emit(StatusCode status, const char *text) {
    if (status == ST_OK) {
        printf("%s\n", text);
    }
    return status;
}

static StatusCode run_filter(Registry *reg, const Command *cmd) {
    Hero chosen[MAX_HEROES];
    Stats stats;
    char kind[PARAM_VALUE];
    char line[OUT_LINE];
    const Param *kind_param;
    size_t kind_len;
    int64_t min_score = 0;
    int total;
    StatusCode status = lex_require(cmd, FILTER_KEYS, 2);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_extra(cmd, FILTER_KEYS, 2);
    if (status != ST_OK) {
        return status;
    }
    kind_param = lex_get(cmd, "kind");
    kind_len = kind_param->raw_len;
    if (kind_len >= sizeof(kind)) {
        kind_len = sizeof(kind) - 1;
    }
    for (size_t i = 0; i < kind_len; i++) {
        kind[i] = (char)tolower((unsigned char)kind_param->value[i]);
    }
    kind[kind_len] = '\0';
    if (strcmp(kind, "active") != 0 && strcmp(kind, "fallen") != 0 && strcmp(kind, "all") != 0) {
        return ST_BAD_ARG;
    }
    status = lex_parse_uint(lex_get(cmd, "min_score"), 0, 100000, &min_score);
    if (status != ST_OK) {
        return status;
    }
    total = srch_filter(reg->heroes, reg->count, kind, min_score, chosen);
    met_summarize(chosen, total, &stats);
    met_summary_line(&stats, line, sizeof(line));
    printf("%s\n", line);
    for (int i = 0; i < total; i++) {
        met_hero_line(&chosen[i], line, sizeof(line));
        printf("%s\n", line);
    }
    return ST_OK;
}

static StatusCode run_score(Registry *reg, const Command *cmd) {
    Hero chosen[MAX_HEROES];
    char line[OUT_LINE];
    int64_t top = 0;
    int total;
    StatusCode status = lex_require(cmd, SCORE_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_extra(cmd, SCORE_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_uint(lex_get(cmd, "top"), 1, 10, &top);
    if (status != ST_OK) {
        return status;
    }
    total = srch_top_k(reg->heroes, reg->count, (size_t)top, chosen);
    printf("LEADERBOARD count=%d top=%lld\n", total, (long long)top);
    for (int i = 0; i < total; i++) {
        met_rank_line((size_t)(i + 1), &chosen[i], line, sizeof(line));
        printf("%s\n", line);
    }
    return ST_OK;
}

static StatusCode run_rollback(Registry *reg, Journal *journal, const Command *cmd) {
    int64_t steps = 0;
    StatusCode status = lex_require(cmd, ROLLBACK_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_reject_extra(cmd, ROLLBACK_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    status = lex_parse_uint(lex_get(cmd, "steps"), 1, 20, &steps);
    if (status != ST_OK) {
        return status;
    }
    if (!jrn_rewind(journal, (size_t)steps, reg)) {
        return ST_NO_HISTORY;
    }
    printf("OK ROLLBACK steps=%lld heroes=%d\n", (long long)steps, reg->count);
    return ST_OK;
}

static StatusCode execute(const char *line, Registry *reg, Journal *journal, int *stop) {
    Command cmd;
    char text[OUT_LINE];
    StatusCode status = lex_tokenize(line, &cmd);
    if (status != ST_OK) {
        return status;
    }
    if (!lex_known_verb(cmd.verb)) {
        return ST_SYNTAX;
    }
    if (strcmp(cmd.verb, "EXIT") == 0 || strcmp(cmd.verb, "QUIT") == 0) {
        if (cmd.count != 0) {
            return ST_SYNTAX;
        }
        *stop = 1;
        return ST_OK;
    }
    if (strcmp(cmd.verb, "REGISTER") == 0) {
        status = ops_register(reg, journal, &cmd, text, sizeof(text));
    } else if (strcmp(cmd.verb, "MOVE") == 0) {
        status = ops_move(reg, journal, &cmd, text, sizeof(text));
    } else if (strcmp(cmd.verb, "ENGAGE") == 0) {
        status = ops_engage(reg, journal, &cmd, text, sizeof(text));
    } else if (strcmp(cmd.verb, "UPGRADE") == 0) {
        status = ops_upgrade(reg, journal, &cmd, text, sizeof(text));
    } else if (strcmp(cmd.verb, "FILTER") == 0) {
        return run_filter(reg, &cmd);
    } else if (strcmp(cmd.verb, "SCORE") == 0) {
        return run_score(reg, &cmd);
    } else if (strcmp(cmd.verb, "ROLLBACK") == 0) {
        return run_rollback(reg, journal, &cmd);
    } else {
        return ST_SYNTAX;
    }
    return emit(status, text);
}

int main(void) {
    Registry reg;
    Journal journal;
    char raw[8192];
    reg.count = 0;
    if (!jrn_init(&journal)) {
        fprintf(stderr, "journal allocation failed\n");
        return 1;
    }
    while (fgets(raw, (int)sizeof(raw), stdin) != NULL) {
        char *begin = raw;
        char *end;
        int stop = 0;
        while (*begin != '\0' && isspace((unsigned char)*begin)) {
            begin++;
        }
        end = begin + strlen(begin);
        while (end > begin && isspace((unsigned char)end[-1])) {
            end--;
        }
        *end = '\0';
        if (*begin == '\0') {
            continue;
        }
        {
            StatusCode status = execute(begin, &reg, &journal, &stop);
            if (status != ST_OK) {
                printf("ERR %s\n", lex_code(status));
                continue;
            }
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    return 0;
}
