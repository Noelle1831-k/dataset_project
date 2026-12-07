#include "common.h"

static Registry registry;
static Journal journal;
static Concept leaderboard_rows[REG_MAX_CONCEPTS];

static void print_error(const char *err) {
    printf("ERR %s\n", err == NULL ? "INTERNAL" : err);
}

static int handle_command(const TokenList *tokens) {
    char command[16];
    char buffer[512];
    const char *err = NULL;
    Concept concept;
    lex_upper_copy(tokens->items[0], command, sizeof(command));
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (tokens->count != 1) {
            print_error("ARGS");
            return 0;
        }
        return 1;
    }
    if (strcmp(command, "REGISTER") == 0) {
        if (ops_register(&registry, &journal, tokens, &concept, &err) != ST_OK) {
            print_error(err);
        } else {
            printf("OK REGISTER id=%s score=%" PRId64 "\n",
                   concept.concept_id, dom_score(&concept));
        }
        return 0;
    }
    if (strcmp(command, "UPDATE") == 0) {
        if (ops_update(&registry, &journal, tokens, &concept, &err) != ST_OK) {
            print_error(err);
        } else {
            printf("OK UPDATE id=%s score=%" PRId64 "\n",
                   concept.concept_id, dom_score(&concept));
        }
        return 0;
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (ops_remove(&registry, &journal, tokens, &concept, &err) != ST_OK) {
            print_error(err);
        } else {
            printf("OK REMOVE id=%s\n", concept.concept_id);
        }
        return 0;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t reverted = 0;
        if (ops_rollback(&registry, &journal, tokens, &reverted, &err) != ST_OK) {
            print_error(err);
        } else {
            printf("OK ROLLBACK reverted=%" PRId64 "\n", reverted);
        }
        return 0;
    }
    if (strcmp(command, "FILTER") == 0) {
        FilterResult result;
        if (srch_filter(&registry, tokens, &result, &err) != ST_OK) {
            print_error(err);
        } else {
            printf("RESULT total=%d shown=%d\n", result.total, result.shown);
            for (int index = 0; index < result.shown; ++index) {
                met_format_concept(&result.rows[index], buffer, sizeof(buffer));
                printf("%s\n", buffer);
            }
        }
        return 0;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        int row_count = 0;
        if (srch_leaderboard(&registry, tokens, leaderboard_rows, &row_count, &err) != ST_OK) {
            print_error(err);
        } else {
            printf("RESULT count=%d\n", row_count);
            for (int index = 0; index < row_count; ++index) {
                printf("RANK %d %s %" PRId64 "\n", index + 1,
                       leaderboard_rows[index].concept_id,
                       dom_score(&leaderboard_rows[index]));
            }
        }
        return 0;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (tokens->count != 1) {
            print_error("ARGS");
        } else {
            ReportSummary summary;
            met_report(&registry, &summary);
            met_format_report(&summary, buffer, sizeof(buffer));
            printf("%s\n", buffer);
        }
        return 0;
    }
    print_error("COMMAND");
    return 0;
}

int main(void) {
    char line[2048];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        int count = lex_tokenize(line, &tokens);
        if (count < 0) {
            print_error("SYNTAX");
            continue;
        }
        if (count == 0) {
            continue;
        }
        if (handle_command(&tokens)) {
            break;
        }
    }
    return 0;
}
