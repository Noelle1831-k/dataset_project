#include "common.h"

static Registry registry_store;

static bool run_line(const char *line, Registry *reg, Journal *jrn) {
    Tokens tokens;
    if (!lex_split(line, &tokens)) {
        puts("ERR SYNTAX");
        return false;
    }
    if (tokens.count == 0) return false;
    char command[MAX_TOKEN];
    lex_upper(tokens.items[0], command);
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) return true;
    if (strcmp(command, "DEFINE") == 0 && tokens.count == 4) {
        char output[OUTPUT_LEN];
        const StatusCode status = ops_define(reg, jrn, tokens.items[1],
                                             tokens.items[2], tokens.items[3],
                                             output, sizeof(output));
        puts(status == ST_OK ? output : st_code(status));
    } else if (strcmp(command, "APPEND") == 0 && tokens.count == 3) {
        char output[OUTPUT_LEN];
        const StatusCode status = ops_append(reg, jrn, tokens.items[1],
                                             tokens.items[2], output, sizeof(output));
        puts(status == ST_OK ? output : st_code(status));
    } else if (strcmp(command, "CONVERT") == 0 && tokens.count == 5) {
        char output[OUTPUT_LEN];
        const StatusCode status = ops_convert(reg, jrn, tokens.items[1], tokens.items[2],
                                              tokens.items[3], tokens.items[4],
                                              output, sizeof(output));
        puts(status == ST_OK ? output : st_code(status));
    } else if (strcmp(command, "FILTER") == 0 && tokens.count == 5) {
        QueryResult result;
        const StatusCode status = srch_filter(reg, tokens.items[1], tokens.items[2],
                                              tokens.items[3], tokens.items[4], &result);
        if (status != ST_OK) {
            puts(st_code(status));
        } else {
            for (int i = 0; i < result.nrows; ++i) puts(result.rows[i]);
            puts(result.summary);
        }
    } else if (strcmp(command, "RANK") == 0 && tokens.count == 4) {
        QueryResult result;
        const StatusCode status = srch_rank(reg, tokens.items[1], tokens.items[2],
                                            tokens.items[3], &result);
        if (status != ST_OK) {
            puts(st_code(status));
        } else {
            for (int i = 0; i < result.nrows; ++i) puts(result.rows[i]);
            puts(result.summary);
        }
    } else if (strcmp(command, "REPORT") == 0 && tokens.count == 3) {
        char output[OUTPUT_LEN];
        const StatusCode status = met_report(reg, tokens.items[1], tokens.items[2],
                                             output, sizeof(output));
        puts(status == ST_OK ? output : st_code(status));
    } else if (strcmp(command, "ROLLBACK") == 0 && tokens.count == 2) {
        int64_t steps = 0;
        if (!lex_int(tokens.items[1], &steps, 1, 1024)) {
            puts("ERR ARG");
        } else if (jrn_empty(jrn)) {
            puts("ERR EMPTY");
        } else {
            const int restored = jrn_rollback(jrn, reg, (int)steps);
            printf("OK ROLLBACK steps=%" PRId64 " restored=%d datasets=%d\n",
                   steps, restored, reg_count(reg));
        }
    } else {
        puts("ERR SYNTAX");
    }
    return false;
}

int main(void) {
    memset(&registry_store, 0, sizeof(registry_store));
    Journal journal;
    memset(&journal, 0, sizeof(journal));
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (run_line(line, &registry_store, &journal)) break;
    }
    return 0;
}
