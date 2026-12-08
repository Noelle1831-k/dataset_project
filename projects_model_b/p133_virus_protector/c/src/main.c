#include "common.h"

static void upper_copy(const char *source, char *target, size_t cap) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        target[index] = (char)toupper((unsigned char)source[index]);
        ++index;
    }
    target[index] = '\0';
}

static void route(Registry *reg, Journal *journal, TokenList *list,
                  Threat *rows) {
    char command[32];
    char out[MAX_LINE];
    upper_copy(list->tokens[0], command, sizeof(command));
    if (strcmp(command, "REGISTER") == 0) {
        ops_register(reg, journal, list->tokens, list->count, out, sizeof(out));
        puts(out);
    } else if (strcmp(command, "SCAN") == 0) {
        ops_scan(reg, journal, list->tokens, list->count, out, sizeof(out));
        puts(out);
    } else if (strcmp(command, "QUARANTINE") == 0) {
        ops_quarantine(reg, journal, list->tokens, list->count, out, sizeof(out));
        puts(out);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        ops_rollback(reg, journal, list->tokens, list->count, out, sizeof(out));
        puts(out);
    } else if (strcmp(command, "FILTER") == 0) {
        int count = 0;
        if (srch_filter(reg, list->tokens, list->count, rows, &count) != ST_OK) {
            puts("ERR ARG");
            return;
        }
        for (int index = 0; index < count; ++index) {
            met_row(&rows[index], out, sizeof(out));
            puts(out);
        }
        printf("COUNT %d\n", count);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        int64_t wanted = 0;
        if (list->count != 2 ||
            !parse_i64(list->tokens[1], 1, 20, &wanted)) {
            puts("ERR ARG");
            return;
        }
        int count = srch_topk(reg, (int)wanted, rows);
        for (int index = 0; index < count; ++index) {
            met_rank(index + 1, &rows[index], out, sizeof(out));
            puts(out);
        }
        printf("SHOWN %d\n", count);
    } else if (strcmp(command, "REPORT") == 0) {
        if (list->count != 1) {
            puts("ERR ARG");
            return;
        }
        Metrics summary;
        int count = reg_sorted(reg, rows);
        met_evaluate(rows, count, &summary);
        char report[3][MAX_LINE];
        met_report(&summary, report);
        for (int index = 0; index < 3; ++index) puts(report[index]);
    } else {
        puts("ERR SYNTAX");
    }
}

int main(void) {
    Registry *reg = (Registry *)calloc(1, sizeof(Registry));
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    Threat *rows = (Threat *)calloc(MAX_ITEMS, sizeof(Threat));
    if (reg == NULL || journal == NULL || rows == NULL) return 0;
    reg_init(reg);
    jrn_init(journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList list;
        lex_line(line, &list);
        if (list.count == 0) continue;
        char command[32];
        upper_copy(list.tokens[0], command, sizeof(command));
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        route(reg, journal, &list, rows);
    }
    free(rows);
    free(journal);
    free(reg);
    return 0;
}
