#include "app.h"

static void handle_create(int argc, char **argv, Store *store, History *history) {
    if (argc != 4) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    char error[32];
    int id = 0;
    if (!parse_int(argv[1], 1, 1000000, &id, error) ||
        !validate_name(argv[2], error)) {
        printf("ERR %s\n", error);
        return;
    }
    int *values = NULL;
    size_t count = 0;
    if (!parse_values(argv[3], &values, &count, error)) {
        printf("ERR %s\n", error);
        return;
    }
    if (!mutation_create(store, id, argv[2], values, count, error)) {
        printf("ERR %s\n", error);
        free(values);
        return;
    }
    free(values);
    history_push_create(history, id);
    printf("OK CREATE %d %zu\n", id, count);
}

static void handle_set(int argc, char **argv, Store *store, History *history) {
    if (argc != 4) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    char error[32];
    int id = 0;
    int pos = 0;
    int value = 0;
    if (!parse_int(argv[1], 1, 1000000, &id, error) ||
        !parse_int(argv[2], 0, MAX_POINTS, &pos, error) ||
        !parse_int(argv[3], -1000000, 1000000, &value, error)) {
        printf("ERR %s\n", error);
        return;
    }
    SetInfo info;
    if (!mutation_set(store, id, pos, value, &info, error)) {
        printf("ERR %s\n", error);
        return;
    }
    history_push_set(history, id, &info);
    Series *series = store_find(store, id);
    printf("OK SET %d %zu\n", id, series->len);
}

static void handle_delete(int argc, char **argv, Store *store, History *history) {
    if (argc != 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    char error[32];
    int id = 0;
    if (!parse_int(argv[1], 1, 1000000, &id, error)) {
        printf("ERR %s\n", error);
        return;
    }
    Series *series = mutation_delete(store, id, error);
    if (series == NULL) {
        printf("ERR %s\n", error);
        return;
    }
    if (!history_push_delete(history, series)) {
        series_free(series);
        printf("ERR INTERNAL\n");
        return;
    }
    printf("OK DELETE %d\n", id);
}

static void handle_trend(int argc, char **argv, Store *store) {
    if (argc != 2 && argc != 3) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    char error[32];
    int id = 0;
    if (!parse_int(argv[1], 1, 1000000, &id, error)) {
        printf("ERR %s\n", error);
        return;
    }
    Series *series = store_find(store, id);
    if (series == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    size_t window = series->len;
    if (argc == 3) {
        int parsed = 0;
        if (!parse_int(argv[2], 2, MAX_POINTS, &parsed, error)) {
            printf("ERR %s\n", error);
            return;
        }
        window = (size_t)parsed;
    }
    if (window < 2 || window > series->len) {
        printf("ERR RANGE\n");
        return;
    }
    Trend trend = analytics_trend(series, window);
    const char *name = trend.dir == 1 ? "UP" : (trend.dir == -1 ? "DOWN" : "FLAT");
    printf("OK TREND %d %s window=%zu first=%d last=%d delta=%d dir=%s score=%lld vol=%lld\n",
           id, series->name, trend.window, trend.first, trend.last, trend.delta,
           name, trend.score, trend.vol);
}

static void handle_rank(int argc, char **argv, Store *store) {
    if (argc != 3) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    char error[32];
    int limit = 0;
    if (!parse_int(argv[1], 1, 512, &limit, error)) {
        printf("ERR %s\n", error);
        return;
    }
    int direction = query_direction(argv[2]);
    if (direction == -2) {
        printf("ERR BAD_DIR\n");
        return;
    }
    RankEntry entries[MAX_SERIES];
    size_t count = ranking_entries(store, direction, (size_t)limit,
                                   entries, MAX_SERIES);
    printf("OK RANK %s %zu\n", argv[2], count);
    size_t index = 0;
    while (index < count) {
        printf("ROW %zu %d %s score=%lld vol=%lld\n", index + 1,
               entries[index].series->id, entries[index].series->name,
               entries[index].trend.score, entries[index].trend.vol);
        index += 1;
    }
}

static void handle_stats(int argc, Store *store) {
    if (argc != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    Stats stat = analytics_stats(store);
    printf("OK STATS series=%d points=%lld mean_len=%lld median_last=%d "
           "up=%d down=%d flat=%d best=%d best_score=%lld\n",
           stat.series, stat.points, stat.mean_len, stat.median,
           stat.up, stat.down, stat.flat, stat.best, stat.best_score);
}

static void dispatch(int argc, char **argv, Store *store, History *history) {
    if (strcmp(argv[0], "CREATE") == 0) {
        handle_create(argc, argv, store, history);
    } else if (strcmp(argv[0], "SET") == 0) {
        handle_set(argc, argv, store, history);
    } else if (strcmp(argv[0], "DELETE") == 0) {
        handle_delete(argc, argv, store, history);
    } else if (strcmp(argv[0], "UNDO") == 0) {
        if (argc != 1) {
            printf("ERR ARG_COUNT\n");
            return;
        }
        char error[32];
        size_t count = 0;
        if (!history_undo(history, store, error, &count)) {
            printf("ERR %s\n", error);
            return;
        }
        printf("OK UNDO %zu\n", count);
    } else if (strcmp(argv[0], "TREND") == 0) {
        handle_trend(argc, argv, store);
    } else if (strcmp(argv[0], "RANK") == 0) {
        handle_rank(argc, argv, store);
    } else if (strcmp(argv[0], "STATS") == 0) {
        handle_stats(argc, store);
    } else {
        printf("ERR UNKNOWN_COMMAND\n");
    }
}

int main(void) {
    Store store;
    History history;
    if (!store_init(&store) || !history_init(&history)) {
        fprintf(stderr, "ERR INTERNAL\n");
        return 1;
    }
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        trim_line(line);
        char *tokens[MAX_ARGS];
        int count = split_tokens(line, tokens, MAX_ARGS);
        if (count < 0) {
            printf("ERR ARG_COUNT\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(count, tokens, &store, &history);
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
