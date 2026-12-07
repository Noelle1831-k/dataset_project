#include "common.h"
static void print_error(StatusCode status) {
    printf("ERR %s\n", dom_status_text(status));
}
static bool handle_line(OperationEngine *engine, char *line) {
    char *parts[64];
    char command[24];
    char metric[24];
    int count = lex_split(line, parts, 64);
    if (count == 0) {
        return false;
    }
    lex_command(parts[0], command, (int)sizeof(command));
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            print_error(ST_BAD_ARG);
            return false;
        }
        return true;
    }
    if (strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0) {
        if (count < 3 || !lex_valid_name(parts[1], TOKEN_MAX)) {
            print_error(ST_BAD_ARG);
            return false;
        }
        OpResult result = strcmp(command, "REGISTER") == 0
            ? ops_register(engine, parts[1], parts + 2, count - 2)
            : ops_update(engine, parts[1], parts + 2, count - 2);
        if (result.status == ST_OK) {
            printf("%s\n", result.text);
        } else {
            print_error(result.status);
        }
        return false;
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (count != 2 || !lex_valid_name(parts[1], TOKEN_MAX)) {
            print_error(ST_BAD_ARG);
            return false;
        }
        OpResult result = ops_remove(engine, parts[1]);
        if (result.status == ST_OK) {
            printf("%s\n", result.text);
        } else {
            print_error(result.status);
        }
        return false;
    }
    if (strcmp(command, "INSPECT") == 0) {
        char csv[512];
        int index;
        if (count != 2 || !lex_valid_name(parts[1], TOKEN_MAX)) {
            print_error(ST_BAD_ARG);
            return false;
        }
        index = reg_find(&engine->reg, parts[1]);
        if (index < 0) {
            print_error(ST_NOT_FOUND);
            return false;
        }
        dom_token_csv(&engine->reg.items[index], csv, (int)sizeof(csv));
        printf("INSPECT %s n=%d\n", engine->reg.items[index].name,
               dom_size(&engine->reg.items[index]));
        printf("TOKENS %s\n", csv);
        return false;
    }
    if (strcmp(command, "COMPARE") == 0) {
        i64 score = 0;
        if (count != 4 || !lex_metric(parts[3], metric, (int)sizeof(metric))) {
            print_error(ST_BAD_ARG);
            return false;
        }
        if (srch_compare(&engine->reg, parts[1], parts[2], metric, &score) != ST_OK) {
            print_error(ST_NOT_FOUND);
            return false;
        }
        printf("COMPARE %s %s %s %lld\n", parts[1], parts[2], metric, score);
        return false;
    }
    if (strcmp(command, "MATRIX") == 0) {
        char ids[REG_MAX_ITEMS][TOKEN_MAX + 1];
        MatrixRow rows[REG_MAX_ITEMS];
        int size;
        if (count != 2 || !lex_metric(parts[1], metric, (int)sizeof(metric))) {
            print_error(ST_BAD_ARG);
            return false;
        }
        size = srch_matrix(&engine->reg, metric, ids, rows, REG_MAX_ITEMS);
        printf("MATRIX %s n=%d\n", metric, size);
        if (size == 0) {
            printf("EMPTY\n");
        }
        for (int row = 0; row < size; row++) {
            printf("%s", rows[row].name);
            for (int col = 0; col < size; col++) {
                printf(" %lld", rows[row].scores[col]);
            }
            printf("\n");
        }
        return false;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        ScoreRow rows[REG_MAX_ITEMS];
        i64 limit_value = 0;
        int limit;
        int found;
        if (count != 4 || !lex_metric(parts[2], metric, (int)sizeof(metric)) ||
            !lex_parse_uint(parts[3], 1, 32, &limit_value)) {
            print_error(ST_BAD_ARG);
            return false;
        }
        limit = (int)limit_value;
        found = srch_ranked(&engine->reg, parts[1], metric, 0, SCALE, limit,
                            rows, REG_MAX_ITEMS);
        if (found < 0) {
            print_error(ST_NOT_FOUND);
            return false;
        }
        printf("LEADERBOARD %s %s k=%d\n", parts[1], metric, limit);
        if (found == 0) {
            printf("EMPTY\n");
        }
        for (int index = 0; index < found; index++) {
            printf("%d %s %lld\n", index + 1, rows[index].name, rows[index].score);
        }
        return false;
    }
    if (strcmp(command, "FILTER") == 0) {
        ScoreRow rows[REG_MAX_ITEMS];
        i64 scores[REG_MAX_ITEMS];
        i64 low = 0;
        i64 high = 0;
        int found;
        Summary summary;
        if (count != 5 || !lex_metric(parts[2], metric, (int)sizeof(metric)) ||
            !lex_parse_uint(parts[3], 0, SCALE, &low) ||
            !lex_parse_uint(parts[4], 0, SCALE, &high) || low > high) {
            print_error(ST_BAD_ARG);
            return false;
        }
        found = srch_ranked(&engine->reg, parts[1], metric, low, high, -1,
                            rows, REG_MAX_ITEMS);
        if (found < 0) {
            print_error(ST_NOT_FOUND);
            return false;
        }
        for (int index = 0; index < found; index++) {
            scores[index] = rows[index].score;
        }
        summary = met_summarize(scores, found);
        printf("FILTER %s %s min=%lld max=%lld count=%d mean=%lld median=%lld "
               "p90=%lld outliers=%d\n", parts[1], metric, low, high, summary.count,
               summary.mean, summary.median, summary.p90, summary.outliers);
        if (found == 0) {
            printf("EMPTY\n");
        }
        for (int index = 0; index < found; index++) {
            printf("%s %lld\n", rows[index].name, rows[index].score);
        }
        return false;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        i64 steps_value = 0;
        OpResult result;
        if (count != 2 || !lex_parse_uint(parts[1], 0, 1000, &steps_value)) {
            print_error(ST_BAD_ARG);
            return false;
        }
        result = ops_rollback(engine, (int)steps_value);
        if (result.status == ST_OK) {
            printf("%s\n", result.text);
        } else {
            print_error(result.status);
        }
        return false;
    }
    print_error(ST_UNKNOWN);
    return false;
}
int main(void) {
    OperationEngine engine;
    char line[4096];
    ops_init(&engine);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        if (handle_line(&engine, line)) {
            break;
        }
    }
    return 0;
}
