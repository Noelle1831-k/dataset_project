#include "common.h"

static void report_command(char **tokens, int count, Registry *registry,
                           char *out, size_t cap) {
    char list[8192];
    const Sniper *sniper_rows[MAX_REPORT_ROWS];
    const Enemy *enemy_rows[MAX_REPORT_ROWS];
    int row_count = 0;
    int64_t value = 0;
    int64_t lane_value = 0;
    int64_t minimum = 0;
    int64_t limit = 0;
    int mode = -1;
    if (!registry->inited) {
        snprintf(out, cap, "ERR NOT_INIT");
        return;
    }
    if (count < 2) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (strcmp(tokens[1], "SUMMARY") == 0) {
        Summary summary;
        if (count != 2) {
            snprintf(out, cap, "ERR SYNTAX");
            return;
        }
        met_summarize(registry, &summary);
        met_format_summary(&summary, out, cap);
        return;
    }
    if (strcmp(tokens[1], "RANK") == 0) {
        if (count != 3) {
            snprintf(out, cap, "ERR SYNTAX");
            return;
        }
        if (lex_parse_int(tokens[2], 1, 50, &value) != ST_OK) {
            snprintf(out, cap, "ERR BAD_ARG");
            return;
        }
        row_count = srch_rank_snipers(registry, (int)value, sniper_rows);
        met_format_rank(sniper_rows, row_count, list, sizeof(list));
        snprintf(out, cap, "REPORT RANK count=%d %s", row_count, list);
        return;
    }
    if (strcmp(tokens[1], "FILTER") != 0) {
        snprintf(out, cap, "ERR UNKNOWN_CMD");
        return;
    }
    if (count != 7) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (strcmp(tokens[2], "SNIPER") != 0 && strcmp(tokens[2], "ENEMY") != 0) {
        snprintf(out, cap, "ERR BAD_ROLE");
        return;
    }
    if (lex_parse_int(tokens[3], 0, 5, &lane_value) != ST_OK ||
        lex_parse_int(tokens[4], 0, 100000, &minimum) != ST_OK) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (strcmp(tokens[2], "SNIPER") == 0) {
        mode = srch_sniper_mode(tokens[5]);
        if (mode < 0) {
            snprintf(out, cap, "ERR BAD_SORT");
            return;
        }
        if (lex_parse_int(tokens[6], 1, 50, &limit) != ST_OK) {
            snprintf(out, cap, "ERR BAD_ARG");
            return;
        }
        row_count = srch_filter_snipers(registry, (int)lane_value, minimum,
                                        mode, (int)limit, sniper_rows);
        met_format_sniper_rows(sniper_rows, row_count, list, sizeof(list));
        snprintf(out, cap, "REPORT FILTER role=SNIPER count=%d %s",
                 row_count, list);
        return;
    }
    {
        mode = srch_enemy_mode(tokens[5]);
        if (mode < 0) {
            snprintf(out, cap, "ERR BAD_SORT");
            return;
        }
        if (lex_parse_int(tokens[6], 1, 50, &limit) != ST_OK) {
            snprintf(out, cap, "ERR BAD_ARG");
            return;
        }
        row_count = srch_filter_enemies(registry, (int)lane_value, minimum,
                                        mode, (int)limit, enemy_rows);
        met_format_enemy_rows(enemy_rows, row_count, list, sizeof(list));
        snprintf(out, cap, "REPORT FILTER role=ENEMY count=%d %s",
                 row_count, list);
    }
}

int main(void) {
    static Registry registry;
    static Registry snapshot_storage[MAX_HISTORY];
    static Journal journal;
    static OperationEngine engine;
    static char line[MAX_LINE];
    static char output[OUT_CAP];
    char *tokens[MAX_TOKENS];
    int token_count;
    jrn_init(&journal, snapshot_storage, MAX_HISTORY);
    ops_init(&engine, &registry, &journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        token_count = lex_split(line, tokens, MAX_TOKENS);
        if (token_count == 0) {
            continue;
        }
        if (token_count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(tokens[0], "INIT") == 0) {
            ops_initialize(&engine, tokens, token_count, output, sizeof(output));
        } else if (strcmp(tokens[0], "REGISTER") == 0) {
            ops_register(&engine, tokens, token_count, output, sizeof(output));
        } else if (strcmp(tokens[0], "SPAWN") == 0) {
            ops_spawn(&engine, tokens, token_count, output, sizeof(output));
        } else if (strcmp(tokens[0], "ENGAGE") == 0) {
            ops_engage(&engine, tokens, token_count, output, sizeof(output));
        } else if (strcmp(tokens[0], "STEP") == 0) {
            ops_step(&engine, tokens, token_count, output, sizeof(output));
        } else if (strcmp(tokens[0], "ROLLBACK") == 0) {
            ops_rollback(&engine, tokens, token_count, output, sizeof(output));
        } else if (strcmp(tokens[0], "REPORT") == 0) {
            report_command(tokens, token_count, &registry, output,
                           sizeof(output));
        } else {
            snprintf(output, sizeof(output), "ERR UNKNOWN_CMD");
        }
        printf("%s\n", output);
    }
    return 0;
}
