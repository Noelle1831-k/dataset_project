#include "common.h"

static int handle_command(Operations *ops, char tokens[][MAX_TOKEN], int count) {
    const char *command = tokens[0];
    char line[MAX_LINE];
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(command, "REGISTER") == 0) {
        OpResult result = ops_reg(ops, tokens, count);
        if (!result.ok) {
            printf("ERR %s\n", result.error);
        } else {
            printf("OK REGISTER id=%s score=%lld status=%s alert=%lld\n",
                   result.finding.id, result.finding.score,
                   result.finding.status, result.finding.alert);
        }
        return 0;
    }
    if (strcmp(command, "UPDATE") == 0) {
        OpResult result = ops_update(ops, tokens, count);
        if (!result.ok) {
            printf("ERR %s\n", result.error);
        } else {
            printf("OK UPDATE id=%s score=%lld status=%s alert=%lld\n",
                   result.finding.id, result.finding.score,
                   result.finding.status, result.finding.alert);
        }
        return 0;
    }
    if (strcmp(command, "REMOVE") == 0) {
        OpResult result = ops_remove(ops, tokens, count);
        if (!result.ok) {
            printf("ERR %s\n", result.error);
        } else {
            printf("OK REMOVE id=%s\n", result.finding.id);
        }
        return 0;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        OpResult result = ops_rollback(ops, tokens, count);
        if (!result.ok) {
            printf("ERR %s\n", result.error);
        } else {
            printf("OK ROLLBACK steps=%lld total=%d\n", result.steps,
                   jrn_size(&ops->journal));
        }
        return 0;
    }
    if (strcmp(command, "FILTER") == 0) {
        FilterPredicate predicates[8];
        int predicate_count = 0;
        char error[32];
        if (!srch_parse_filters(tokens + 1, count - 1, predicates,
                                &predicate_count, error)) {
            printf("ERR %s\n", error);
            return 0;
        }
        Finding *rows = NULL;
        int row_count = srch_filter(&ops->registry, predicates,
                                    predicate_count, &rows);
        printf("RESULT count=%d\n", row_count);
        for (int i = 0; i < row_count; i++) {
            met_row(&rows[i], line);
            printf("%s\n", line);
        }
        free(rows);
        return 0;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        if (count > 2) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        long long top = 5;
        if (count == 2) {
            int valid = 0;
            top = lex_parse_int(tokens[1], &valid);
            if (!valid || top < 1 || top > 100) {
                printf("ERR ARG\n");
                return 0;
            }
        }
        Finding *rows = NULL;
        int row_count = srch_leaderboard(&ops->registry, top, &rows);
        printf("BOARD count=%d\n", row_count);
        for (int i = 0; i < row_count; i++) {
            printf("RANK pos=%d id=%s score=%lld severity=%lld\n", i + 1,
                   rows[i].id, rows[i].score, rows[i].severity);
        }
        free(rows);
        return 0;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        char header[MAX_LINE];
        char score_line[MAX_LINE];
        met_report(&ops->registry, header, score_line);
        printf("%s\n%s\n", header, score_line);
        return 0;
    }
    printf("ERR COMMAND\n");
    return 0;
}

int main(void) {
    Operations ops;
    ops_init(&ops);
    char input[MAX_LINE];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        int count = lex_split(input, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (handle_command(&ops, tokens, count)) {
            break;
        }
    }
    ops_free(&ops);
    return 0;
}
