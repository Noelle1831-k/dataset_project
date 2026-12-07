#include "common.h"

static void query_blocks(char **tokens, int count, Registry *reg) {
    int color = -1;
    if (count == 3) {
        char key[MAX_TOKEN];
        lex_upper(key, tokens[2], sizeof(key));
        if (strncmp(key, "COLOR=", 6) == 0) color = dom_parse_color(tokens[2] + 6);
        else {
            printf("ERR ARG_COUNT\n");
            return;
        }
        if (color < 0) {
            printf("ERR COLOR\n");
            return;
        }
    } else if (count != 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    Block rows[MAX_BLOCKS];
    int n = srch_blocks(reg, color, rows, MAX_BLOCKS);
    printf("OK QUERY BLOCKS n=%d\n", n);
    for (int i = 0; i < n; i++) {
        printf("BLOCK id=%d color=%s cell=%d,%d\n", rows[i].id,
               dom_color_name(rows[i].color), rows[i].row, rows[i].col);
    }
}

static void query_links(char **tokens, int count, Registry *reg) {
    (void)tokens;
    if (count != 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    Link rows[MAX_LINKS];
    int n = srch_links(reg, rows, MAX_LINKS);
    printf("OK QUERY LINKS n=%d\n", n);
    for (int i = 0; i < n; i++) {
        printf("LINK a=%d b=%d color=%s\n", rows[i].a, rows[i].b,
               dom_color_name(rows[i].color));
    }
}

static void query_top(char **tokens, int count, Registry *reg) {
    if (count != 3) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    int64_t limit = 0;
    if (!lex_int(tokens[2], 1, MAX_TOP, &limit)) {
        printf("ERR RANGE\n");
        return;
    }
    RankRow rows[4];
    int n = srch_leaderboard(reg, (int)limit, rows, 4);
    printf("OK QUERY TOP n=%d\n", n);
    for (int i = 0; i < n; i++) {
        printf("RANK rank=%d color=%s links=%d score=%" PRId64 "\n",
               i + 1, rows[i].color, rows[i].links, rows[i].score);
    }
}

static void query_stats(char **tokens, int count, Registry *reg) {
    (void)tokens;
    if (count != 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    StatsData data = met_rollup(reg);
    char line[MAX_LINE];
    met_render_stats(&data, line, sizeof(line));
    printf("%s\n", line);
}

static void query_history(char **tokens, int count, Journal *journal) {
    (void)tokens;
    if (count != 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    printf("OK QUERY HISTORY n=%d\n", journal->count);
    for (int i = 0; i < journal->count; i++) {
        printf("HIST seq=%d action=%s\n", i + 1, journal->actions[i]);
    }
}

static void handle_query(char **tokens, int count, Registry *reg, Journal *journal) {
    if (count < 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    char kind[MAX_TOKEN];
    lex_upper(kind, tokens[1], sizeof(kind));
    if (strcmp(kind, "BLOCKS") == 0) query_blocks(tokens, count, reg);
    else if (strcmp(kind, "LINKS") == 0) query_links(tokens, count, reg);
    else if (strcmp(kind, "TOP") == 0) query_top(tokens, count, reg);
    else if (strcmp(kind, "STATS") == 0) query_stats(tokens, count, reg);
    else if (strcmp(kind, "HISTORY") == 0) query_history(tokens, count, journal);
    else printf("ERR QUERY\n");
}

int main(void) {
    static Journal journal;
    Registry registry;
    Engine engine = {&registry, &journal};
    char buffer[MAX_LINE];
    char result[MAX_LINE];
    char command[MAX_TOKEN];
    memset(&registry, 0, sizeof(registry));
    jrn_clear(&journal);
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = lex_split(buffer, tokens, MAX_TOKENS);
        if (count == 0) continue;
        lex_upper(command, tokens[0], sizeof(command));
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        if (strcmp(command, "INIT") == 0) {
            ops_init(&engine, tokens, count, result, sizeof(result));
            printf("%s\n", result);
            continue;
        }
        if (registry.width <= 0) {
            printf("ERR STATE\n");
            continue;
        }
        if (strcmp(command, "PLACE") == 0) {
            ops_place(&engine, tokens, count, result, sizeof(result));
            printf("%s\n", result);
        } else if (strcmp(command, "LINK") == 0) {
            ops_link(&engine, tokens, count, result, sizeof(result));
            printf("%s\n", result);
        } else if (strcmp(command, "UNDO") == 0) {
            ops_undo(&engine, tokens, count, result, sizeof(result));
            printf("%s\n", result);
        } else if (strcmp(command, "EVAL") == 0) {
            if (count != 1) {
                printf("ERR ARG_COUNT\n");
            } else {
                EvalData data = met_eval(&registry);
                met_render_eval(&data, result, sizeof(result));
                printf("%s\n", result);
            }
        } else if (strcmp(command, "QUERY") == 0) {
            handle_query(tokens, count, &registry, &journal);
        } else {
            printf("ERR UNKNOWN_CMD\n");
        }
    }
    return 0;
}
