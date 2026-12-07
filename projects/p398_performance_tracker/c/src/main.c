#include "app.h"

static int handle_command(char *tokens[], int count, Store *store,
                          History *history) {
    const char *command = tokens[0];
    if (strcmp(command, "ADD") == 0) {
        if (count != 6) {
            printf("ERR ARG\n");
            return 0;
        }
        int athlete_id = 0;
        if (!parse_integer(tokens[1], &athlete_id)) {
            printf("ERR ARG\n");
            return 0;
        }
        if (athlete_id < 1 || athlete_id > 1000000) {
            printf("ERR RANGE\n");
            return 0;
        }
        if (!valid_name(tokens[2])) {
            printf("ERR ARG\n");
            return 0;
        }
        int values[3];
        int index = 0;
        while (index < 3) {
            if (!parse_integer(tokens[index + 3], &values[index])) {
                printf("ERR ARG\n");
                return 0;
            }
            if (values[index] < 0 || values[index] > 100) {
                printf("ERR RANGE\n");
                return 0;
            }
            index += 1;
        }
        const char *code = mutation_add(store, history, athlete_id, tokens[2],
                                        values[0], values[1], values[2]);
        if (code != NULL) {
            printf("ERR %s\n", code);
        } else {
            printf("OK ADD %d\n", athlete_id);
        }
        return 0;
    }

    if (strcmp(command, "SET") == 0) {
        if (count != 4) {
            printf("ERR ARG\n");
            return 0;
        }
        int athlete_id = 0;
        if (!parse_integer(tokens[1], &athlete_id)) {
            printf("ERR ARG\n");
            return 0;
        }
        if (athlete_id < 1 || athlete_id > 1000000) {
            printf("ERR RANGE\n");
            return 0;
        }
        int metric = 0;
        if (!parse_metric_token(tokens[2], &metric, 0)) {
            printf("ERR METRIC\n");
            return 0;
        }
        int value = 0;
        if (!parse_integer(tokens[3], &value)) {
            printf("ERR ARG\n");
            return 0;
        }
        if (value < 0 || value > metric_limit(metric)) {
            printf("ERR RANGE\n");
            return 0;
        }
        const char *code = mutation_set(store, history, athlete_id, metric, value);
        if (code != NULL) {
            printf("ERR %s\n", code);
        } else {
            printf("OK SET %d %s %d\n", athlete_id, metric_name(metric), value);
        }
        return 0;
    }

    if (strcmp(command, "DEL") == 0) {
        if (count != 2) {
            printf("ERR ARG\n");
            return 0;
        }
        int athlete_id = 0;
        if (!parse_integer(tokens[1], &athlete_id)) {
            printf("ERR ARG\n");
            return 0;
        }
        if (athlete_id < 1 || athlete_id > 1000000) {
            printf("ERR RANGE\n");
            return 0;
        }
        const char *code = mutation_delete(store, history, athlete_id);
        if (code != NULL) {
            printf("ERR %s\n", code);
        } else {
            printf("OK DEL %d\n", athlete_id);
        }
        return 0;
    }

    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return 0;
        }
        int kind = 0;
        int athlete_id = 0;
        if (!mutation_undo(store, history, &kind, &athlete_id)) {
            printf("ERR EMPTY\n");
        } else {
            printf("OK UNDO %s %d\n", action_name(kind), athlete_id);
        }
        return 0;
    }

    if (strcmp(command, "LIST") == 0) {
        if (count != 1 && count != 3) {
            printf("ERR ARG\n");
            return 0;
        }
        int metric = TOTAL;
        int minimum = 0;
        int filtered = count == 3;
        if (filtered) {
            if (!parse_metric_token(tokens[1], &metric, 1)) {
                printf("ERR METRIC\n");
                return 0;
            }
            if (!parse_integer(tokens[2], &minimum)) {
                printf("ERR ARG\n");
                return 0;
            }
            if (minimum < 0 || minimum > metric_limit(metric)) {
                printf("ERR RANGE\n");
                return 0;
            }
        }
        Athlete rows[CAPACITY];
        int row_count = query_list(store, metric, minimum, filtered, rows, CAPACITY);
        if (row_count == 0) {
            printf("NONE\n");
            return 0;
        }
        int index = 0;
        while (index < row_count) {
            const Athlete *athlete = &rows[index];
            printf("ATH %d %s %d %d %d %d\n", athlete->id, athlete->name,
                   athlete->speed, athlete->agility, athlete->accuracy,
                   athlete_total(athlete));
            index += 1;
        }
        return 0;
    }

    if (strcmp(command, "TOP") == 0) {
        if (count != 2 && count != 3) {
            printf("ERR ARG\n");
            return 0;
        }
        int limit = 0;
        if (!parse_integer(tokens[1], &limit)) {
            printf("ERR ARG\n");
            return 0;
        }
        if (limit < 1 || limit > 500) {
            printf("ERR RANGE\n");
            return 0;
        }
        int metric = TOTAL;
        if (count == 3 && !parse_metric_token(tokens[2], &metric, 1)) {
            printf("ERR METRIC\n");
            return 0;
        }
        RankRow rows[CAPACITY];
        int row_count = ranking_top(store, limit, metric, rows, CAPACITY);
        if (row_count == 0) {
            printf("NONE\n");
            return 0;
        }
        int position = 0;
        while (position < row_count) {
            printf("RANK %d %d %s %d\n", position + 1, rows[position].athlete.id,
                   rows[position].athlete.name, rows[position].value);
            position += 1;
        }
        return 0;
    }

    if (strcmp(command, "STATS") == 0) {
        if (count != 1 && count != 2) {
            printf("ERR ARG\n");
            return 0;
        }
        int metric = TOTAL;
        if (count == 2 && !parse_metric_token(tokens[1], &metric, 1)) {
            printf("ERR METRIC\n");
            return 0;
        }
        Stats stats = analytics_summarize(store, metric);
        char report[256];
        analytics_format(&stats, report, sizeof(report));
        printf("%s\n", report);
        return 0;
    }

    if (strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            printf("ERR ARG\n");
            return 0;
        }
        return 1;
    }

    printf("ERR SYNTAX\n");
    return 0;
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[512];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (handle_command(tokens, count, &store, &history)) {
            break;
        }
    }
    return 0;
}
