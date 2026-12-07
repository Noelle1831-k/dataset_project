#include "app.h"

static Store g_store;
static History g_history;
static Leg g_rows[CAPACITY];

static void dispatch(char tokens[][TOKEN_MAX], int n) {
    const char *cmd = tokens[0];
    int argc = n - 1;
    if (strcmp(cmd, "ADD") == 0) {
        if (argc != 5) {
            puts("ERR BAD_ARGS");
            return;
        }
        int mode = parse_mode(tokens[1]);
        if (mode < 0) {
            puts("ERR BAD_MODE");
            return;
        }
        if (!valid_stop(tokens[2]) || !valid_stop(tokens[3])) {
            puts("ERR BAD_ARGS");
            return;
        }
        long long dist = 0;
        long long dur = 0;
        if (!parse_uint(tokens[4], &dist) || !parse_uint(tokens[5], &dur)) {
            puts("ERR BAD_ARGS");
            return;
        }
        if (dist <= 0 || dur <= 0) {
            puts("ERR BAD_ARGS");
            return;
        }
        int leg_id = 0;
        const char *err = mutate_add(&g_store, &g_history, mode, tokens[2], tokens[3], dist, dur, &leg_id);
        if (err != NULL) {
            puts(err);
        } else {
            printf("OK %d\n", leg_id);
        }
        return;
    }
    if (strcmp(cmd, "UPD") == 0) {
        if (argc != 3) {
            puts("ERR BAD_ARGS");
            return;
        }
        long long leg_id = 0;
        long long dist = 0;
        long long dur = 0;
        if (!parse_uint(tokens[1], &leg_id) || !parse_uint(tokens[2], &dist) || !parse_uint(tokens[3], &dur)) {
            puts("ERR BAD_ARGS");
            return;
        }
        if (leg_id == 0) {
            puts("ERR BAD_ID");
            return;
        }
        if (dist <= 0 || dur <= 0) {
            puts("ERR BAD_ARGS");
            return;
        }
        int out_id = 0;
        const char *err = mutate_update(&g_store, &g_history, (int)leg_id, dist, dur, &out_id);
        if (err != NULL) {
            puts(err);
        } else {
            printf("OK %d\n", out_id);
        }
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        if (argc != 1) {
            puts("ERR BAD_ARGS");
            return;
        }
        long long leg_id = 0;
        if (!parse_uint(tokens[1], &leg_id)) {
            puts("ERR BAD_ARGS");
            return;
        }
        if (leg_id == 0) {
            puts("ERR BAD_ID");
            return;
        }
        int out_id = 0;
        const char *err = mutate_delete(&g_store, &g_history, (int)leg_id, &out_id);
        if (err != NULL) {
            puts(err);
        } else {
            printf("OK %d\n", out_id);
        }
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        if (argc != 2) {
            puts("ERR BAD_ARGS");
            return;
        }
        int mode = parse_mode(tokens[1]);
        if (mode < 0) {
            puts("ERR BAD_MODE");
            return;
        }
        long long limit = 0;
        if (!parse_uint(tokens[2], &limit)) {
            puts("ERR BAD_ARGS");
            return;
        }
        int count = query_list(&g_store, mode, limit, g_rows, CAPACITY);
        for (int i = 0; i < count; i += 1) {
            printf("ROW %d %s %s %s %lld %lld\n", g_rows[i].id, mode_name(g_rows[i].mode), g_rows[i].src, g_rows[i].dst, g_rows[i].dist, g_rows[i].dur);
        }
        printf("END %d\n", count);
        return;
    }
    if (strcmp(cmd, "ROUTE") == 0) {
        if (argc != 2) {
            puts("ERR BAD_ARGS");
            return;
        }
        if (!valid_stop(tokens[1]) || !valid_stop(tokens[2])) {
            puts("ERR BAD_ARGS");
            return;
        }
        if (strcmp(tokens[1], tokens[2]) == 0) {
            puts("ERR SAME_STOP");
            return;
        }
        RouteResult route;
        if (!query_route(&g_store, tokens[1], tokens[2], &route)) {
            puts("ERR NO_ROUTE");
            return;
        }
        printf("ROUTE %d %lld %lld", route.count, route.dur, route.dist);
        for (int i = 0; i < route.count; i += 1) {
            printf(" %d", route.ids[i]);
        }
        printf("\n");
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        if (argc != 2) {
            puts("ERR BAD_ARGS");
            return;
        }
        int mode = parse_mode(tokens[1]);
        if (mode < 0) {
            puts("ERR BAD_MODE");
            return;
        }
        long long limit = 0;
        if (!parse_uint(tokens[2], &limit) || limit == 0) {
            puts("ERR BAD_ARGS");
            return;
        }
        int taken = rank_top(&g_store, mode, limit, g_rows, CAPACITY);
        printf("RANK %d\n", taken);
        for (int i = 0; i < taken; i += 1) {
            printf("R %d %d %lld %lld %lld\n", i + 1, g_rows[i].id, rank_speed_bp(&g_rows[i]), g_rows[i].dist, g_rows[i].dur);
        }
        printf("END %d\n", taken);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (argc != 0) {
            puts("ERR BAD_ARGS");
            return;
        }
        char text[128];
        for (int mode = 0; mode < MODE_COUNT; mode += 1) {
            analytics_mode_line(&g_store, mode, text, sizeof(text));
            puts(text);
        }
        analytics_total_line(&g_store, text, sizeof(text));
        puts(text);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (argc != 0) {
            puts("ERR BAD_ARGS");
            return;
        }
        int undone = 0;
        if (!history_undo(&g_history, &g_store, &undone)) {
            puts("ERR EMPTY_HISTORY");
        } else {
            printf("OK %d\n", undone);
        }
        return;
    }
    puts("ERR UNKNOWN_CMD");
}

int main(void) {
    store_init(&g_store);
    history_init(&g_history);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_MAX];
        int count = tokenize_line(line, tokens);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(tokens, count);
    }
    return 0;
}
