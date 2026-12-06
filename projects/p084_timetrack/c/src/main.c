#include "app.h"

static Store g_store;
static History g_history;
static Entry g_rows[MAX_ENTRIES];

static void handle_add(char tokens[][MAX_TOKEN], int count) {
    if (count != 4) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_id(tokens[1]) || !valid_category(tokens[2])) {
        printf("ERR ARG\n");
        return;
    }
    int minutes = 0;
    if (!parse_bounded(tokens[3], 0, MAX_MINUTES, &minutes)) {
        printf("ERR DUR\n");
        return;
    }
    char out[128];
    mutation_add(&g_store, &g_history, tokens[1], tokens[2], minutes, out, 128);
    printf("%s\n", out);
}

static void handle_update(char tokens[][MAX_TOKEN], int count) {
    if (count != 4) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_id(tokens[1]) || !valid_category(tokens[2])) {
        printf("ERR ARG\n");
        return;
    }
    int minutes = 0;
    if (!parse_bounded(tokens[3], 0, MAX_MINUTES, &minutes)) {
        printf("ERR DUR\n");
        return;
    }
    char out[128];
    mutation_update(&g_store, &g_history, tokens[1], tokens[2], minutes, out, 128);
    printf("%s\n", out);
}

static void handle_delete(char tokens[][MAX_TOKEN], int count) {
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    char out[128];
    mutation_delete(&g_store, &g_history, tokens[1], out, 128);
    printf("%s\n", out);
}

static void handle_list(char tokens[][MAX_TOKEN], int count) {
    if (count != 1 && count != 2 && count != 4) {
        printf("ERR ARG\n");
        return;
    }
    char category[MAX_TOKEN];
    int has_filter = 0;
    int offset = 0;
    int limit = MAX_LIMIT;
    if (count >= 2) {
        if (!query_filter(tokens[1], category, &has_filter)) {
            printf("ERR ARG\n");
            return;
        }
    }
    if (count == 4) {
        if (!parse_bounded(tokens[2], 0, MAX_OFFSET, &offset) ||
            !parse_bounded(tokens[3], 0, MAX_LIMIT, &limit)) {
            printf("ERR ARG\n");
            return;
        }
    }
    int rows = query_list(&g_store, category, has_filter, offset, limit, g_rows);
    for (int index = 0; index < rows; index += 1) {
        printf("ROW %s %s %d\n", g_rows[index].entry_id, g_rows[index].category,
               g_rows[index].minutes);
    }
    printf("END %d\n", rows);
}

static void handle_top(char tokens[][MAX_TOKEN], int count) {
    if (count != 2 && count != 3) {
        printf("ERR ARG\n");
        return;
    }
    int limit = 0;
    if (!parse_bounded(tokens[1], 1, MAX_TOP, &limit)) {
        printf("ERR ARG\n");
        return;
    }
    char category[MAX_TOKEN];
    int has_filter = 0;
    if (count == 3) {
        if (!query_filter(tokens[2], category, &has_filter)) {
            printf("ERR ARG\n");
            return;
        }
    }
    int rows = ranking_top(&g_store, limit, category, has_filter, g_rows);
    for (int index = 0; index < rows; index += 1) {
        printf("TOP %d %s %s %d\n", index + 1, g_rows[index].entry_id,
               g_rows[index].category, g_rows[index].minutes);
    }
    printf("END %d\n", rows);
}

static void handle_category(char tokens[][MAX_TOKEN], int count) {
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_category(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    CategorySummary summary;
    if (!category_summary(&g_store, tokens[1], &summary)) {
        printf("ERR NOCAT\n");
        return;
    }
    char out[128];
    format_category(&summary, out, 128);
    printf("%s\n", out);
}

static int dispatch(char tokens[][MAX_TOKEN], int count) {
    if (count == 0) {
        return 0;
    }
    const char *command = tokens[0];
    if (strcmp(command, "ADD") == 0) {
        handle_add(tokens, count);
        return 0;
    }
    if (strcmp(command, "UPDATE") == 0) {
        handle_update(tokens, count);
        return 0;
    }
    if (strcmp(command, "DEL") == 0) {
        handle_delete(tokens, count);
        return 0;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return 0;
        }
        char entry_id[MAX_TOKEN];
        const char *status = undo_last(&g_store, &g_history, entry_id);
        if (strcmp(status, "OK") != 0) {
            printf("%s\n", status);
            return 0;
        }
        printf("OK UNDO %s\n", entry_id);
        return 0;
    }
    if (strcmp(command, "LIST") == 0) {
        handle_list(tokens, count);
        return 0;
    }
    if (strcmp(command, "TOP") == 0) {
        handle_top(tokens, count);
        return 0;
    }
    if (strcmp(command, "CAT") == 0) {
        handle_category(tokens, count);
        return 0;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return 0;
        }
        Stats stats;
        compute_stats(&g_store, &stats);
        char out[256];
        format_stats(&stats, out, 256);
        printf("%s\n", out);
        return 0;
    }
    if (strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return 0;
        }
        return 1;
    }
    printf("ERR CMD\n");
    return 0;
}

int main(void) {
    char line[512];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    store_init(&g_store);
    history_init(&g_history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        int stop = dispatch(tokens, count);
        if (stop) {
            break;
        }
    }
    return 0;
}
