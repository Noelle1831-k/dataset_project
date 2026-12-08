#include "common.h"

static Registry registry;
static JournalLog journal_log;
static FileRecord snapshot[REG_CAPACITY];
static FileRecord filtered[REG_CAPACITY];

static void print_status(FILE *out, StatusCode status) {
    const char *code = "CMD";
    if (status == ST_BAD_ARG) {
        code = "ARG";
    } else if (status == ST_NOT_FOUND) {
        code = "NOTFOUND";
    } else if (status == ST_EMPTY) {
        code = "EMPTY";
    } else if (status == ST_EXISTS) {
        code = "EXISTS";
    } else if (status == ST_RANGE) {
        code = "RANGE";
    } else if (status == ST_SYNTAX) {
        code = "SYNTAX";
    }
    fprintf(out, "ERR %s\n", code);
}

static void handle_filter(const TokenList *tokens, FILE *out) {
    if (tokens->count != 3) {
        print_status(out, ST_SYNTAX);
        return;
    }
    int64_t minimum = 0;
    int64_t maximum = 0;
    if (!lex_parse_uint(tokens->items[1], 0, 10000, &minimum) ||
        !lex_parse_uint(tokens->items[2], 0, 10000, &maximum) || minimum > maximum) {
        print_status(out, ST_RANGE);
        return;
    }
    int count = reg_snapshot(&registry, snapshot, REG_CAPACITY);
    int selected = srch_filter(snapshot, count, minimum, maximum, filtered, REG_CAPACITY);
    srch_print_filter(out, filtered, selected);
}

static void handle_leaderboard(const TokenList *tokens, FILE *out) {
    if (tokens->count != 2) {
        print_status(out, ST_SYNTAX);
        return;
    }
    int64_t k = 0;
    if (!lex_parse_uint(tokens->items[1], 1, 1000, &k)) {
        print_status(out, ST_RANGE);
        return;
    }
    if (registry.count == 0) {
        print_status(out, ST_EMPTY);
        return;
    }
    int count = reg_snapshot(&registry, snapshot, REG_CAPACITY);
    int selected = srch_top_k(snapshot, count, (int)k, filtered, REG_CAPACITY);
    srch_print_leaderboard(out, filtered, selected);
}

static void handle_report(const TokenList *tokens, FILE *out) {
    if (tokens->count != 1) {
        print_status(out, ST_SYNTAX);
        return;
    }
    int count = reg_snapshot(&registry, snapshot, REG_CAPACITY);
    CoverageSummary summary;
    met_summarize(snapshot, count, &summary);
    met_print_report(out, &summary);
}

int main(void) {
    char command[TOKEN_LENGTH];
    char line[2048];
    TokenList tokens;
    reg_init(&registry);
    jrn_init(&journal_log);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        lex_tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        lex_command(&tokens, command, sizeof(command));
        StatusCode status = ST_OK;
        if (strcmp(command, "REGISTER") == 0) {
            status = ops_register(&(OpsContext){&registry, &journal_log}, &tokens, stdout);
        } else if (strcmp(command, "UPDATE") == 0) {
            status = ops_update(&(OpsContext){&registry, &journal_log}, &tokens, stdout);
        } else if (strcmp(command, "REMOVE") == 0) {
            status = ops_remove(&(OpsContext){&registry, &journal_log}, &tokens, stdout);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            status = ops_rollback(&(OpsContext){&registry, &journal_log}, &tokens, stdout);
        } else if (strcmp(command, "FILTER") == 0) {
            handle_filter(&tokens, stdout);
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            handle_leaderboard(&tokens, stdout);
        } else if (strcmp(command, "REPORT") == 0) {
            handle_report(&tokens, stdout);
        } else if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (tokens.count != 1) {
                print_status(stdout, ST_SYNTAX);
            } else {
                break;
            }
        } else {
            print_status(stdout, ST_CMD);
        }
        if (status != ST_OK) {
            print_status(stdout, status);
        }
    }
    return 0;
}
