#include "common.h"

typedef enum {
    CMD_NONE = 0,
    CMD_REGISTER,
    CMD_UPDATE,
    CMD_REMOVE,
    CMD_FORM,
    CMD_EVAL,
    CMD_LEADERBOARD,
    CMD_ROLLBACK,
    CMD_EXIT
} CommandId;

typedef struct {
    const char *name;
    CommandId id;
} CommandEntry;

static const CommandEntry COMMAND_TABLE[] = {
    {"REGISTER", CMD_REGISTER},
    {"UPDATE", CMD_UPDATE},
    {"REMOVE", CMD_REMOVE},
    {"FORM", CMD_FORM},
    {"EVAL", CMD_EVAL},
    {"LEADERBOARD", CMD_LEADERBOARD},
    {"ROLLBACK", CMD_ROLLBACK},
    {"EXIT", CMD_EXIT},
    {"QUIT", CMD_EXIT},
};

static CommandId lookup_command(const char *name) {
    int total = (int)(sizeof(COMMAND_TABLE) / sizeof(COMMAND_TABLE[0]));
    for (int i = 0; i < total; ++i) {
        if (strcmp(COMMAND_TABLE[i].name, name) == 0) {
            return COMMAND_TABLE[i].id;
        }
    }
    return CMD_NONE;
}

static char *trim_line(char *text) {
    while (*text != '\0' && isspace((unsigned char)*text)) {
        ++text;
    }
    size_t length = strlen(text);
    while (length > 0 && isspace((unsigned char)text[length - 1])) {
        text[length - 1] = '\0';
        --length;
    }
    return text;
}

static void handle_eval(Registry *reg, const ParsedLine *line) {
    static const char *const keys[] = {"pid"};
    const char *extra = NULL;
    char buf[RESULT_BUF];
    if (!lex_check_keys(line, keys, 1, &extra)) {
        printf("ERR SYNTAX key=%s\n", extra);
        return;
    }
    const char *pid = lex_arg(line, "pid");
    if (pid == NULL) {
        Stats stats;
        met_build_stats(reg, &stats);
        met_render_stats(&stats, buf, sizeof(buf));
        puts(buf);
        return;
    }
    if (!lex_valid_id(pid)) {
        puts("ERR BAD_ARG pid");
        return;
    }
    Party *party = reg_find_party(reg, pid);
    if (party == NULL) {
        printf("ERR NOT_FOUND pid=%s\n", pid);
        return;
    }
    Character picked[MAX_MEMBERS];
    int count = srch_resolve_members(reg, party, picked, MAX_MEMBERS);
    if (count == 0) {
        printf("ERR EMPTY pid=%s\n", pid);
        return;
    }
    Entry entry = ops_score(party, picked, count);
    ops_render_eval(&entry, buf, sizeof(buf));
    puts(buf);
}

static void handle_leaderboard(Registry *reg, const ParsedLine *line) {
    static const char *const keys[] = {"k"};
    const char *extra = NULL;
    int64_t limit = 0;
    if (!lex_check_keys(line, keys, 1, &extra)) {
        printf("ERR SYNTAX key=%s\n", extra);
        return;
    }
    if (!lex_int_arg(line, "k", &limit) || limit < 1 || limit > MAX_TOP_K) {
        puts("ERR BAD_ARG k");
        return;
    }
    Entry rows[MAX_TOP_K];
    int shown = srch_leaderboard(reg, limit, rows, MAX_TOP_K);
    if (shown == 0) {
        puts("ERR EMPTY parties");
        return;
    }
    printf("OK LEADERBOARD k=%" PRId64 " shown=%d\n", limit, shown);
    char buf[RESULT_BUF];
    for (int i = 0; i < shown; ++i) {
        met_render_rank(i + 1, &rows[i], buf, sizeof(buf));
        puts(buf);
    }
}

static void handle_rollback(Registry *reg, Journal *journal, const ParsedLine *line) {
    static const char *const keys[] = {"n"};
    const char *extra = NULL;
    int64_t steps = 0;
    if (!lex_check_keys(line, keys, 1, &extra)) {
        printf("ERR SYNTAX key=%s\n", extra);
        return;
    }
    if (!lex_int_arg(line, "n", &steps) || steps < 1 || steps > MAX_JOURNAL) {
        puts("ERR BAD_ARG n");
        return;
    }
    if (jrn_depth(journal) == 0) {
        puts("ERR EMPTY journal");
        return;
    }
    int applied = jrn_rollback(journal, reg, (int)steps);
    printf("OK ROLLBACK n=%d seq=%d\n", applied, jrn_depth(journal));
}

int main(void) {
    Registry *reg = (Registry *)calloc(1, sizeof(Registry));
    Journal *journal = jrn_create();
    if (reg == NULL || journal == NULL) {
        free(reg);
        return 1;
    }
    OpEngine eng;
    eng.reg = reg;
    eng.journal = journal;
    char input[LINE_MAX_CHARS];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        char *text = trim_line(input);
        if (*text == '\0') {
            continue;
        }
        ParsedLine line;
        lex_parse_line(text, &line);
        if (line.error[0] != '\0') {
            puts(line.error);
            continue;
        }
        if (line.cmd == NULL) {
            continue;
        }
        CommandId id = lookup_command(line.cmd);
        if (id == CMD_REGISTER) {
            puts(ops_register(&eng, &line).line);
        } else if (id == CMD_UPDATE) {
            puts(ops_update(&eng, &line).line);
        } else if (id == CMD_REMOVE) {
            puts(ops_remove(&eng, &line).line);
        } else if (id == CMD_FORM) {
            puts(ops_form(&eng, &line).line);
        } else if (id == CMD_EVAL) {
            handle_eval(reg, &line);
        } else if (id == CMD_LEADERBOARD) {
            handle_leaderboard(reg, &line);
        } else if (id == CMD_ROLLBACK) {
            handle_rollback(reg, journal, &line);
        } else if (id == CMD_EXIT) {
            if (line.arg_count > 0) {
                puts("ERR SYNTAX exit_takes_no_args");
                continue;
            }
            break;
        } else {
            printf("ERR UNKNOWN cmd=%s\n", line.cmd);
        }
    }
    jrn_destroy(journal);
    free(reg);
    return 0;
}
