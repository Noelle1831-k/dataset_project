#include "app.h"

static void print_status(int status, const char *ok_message) {
    if (status == 0) {
        printf("%s\n", ok_message);
    } else if (status == 1) {
        printf("ERR FULL\n");
    } else if (status == 2) {
        printf("ERR DUP_ID\n");
    } else if (status == 3) {
        printf("ERR FULL_HISTORY\n");
    } else {
        printf("ERR NOT_FOUND\n");
    }
}

static void handle_add(Store *store, History *history, char **parts, int count) {
    if (count != 9) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_name(parts[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!valid_name(parts[2]) || !valid_name(parts[3])) {
        printf("ERR BAD_NAME\n");
        return;
    }
    if (!valid_mode(parts[4])) {
        printf("ERR BAD_MODE\n");
        return;
    }
    int distance = 0;
    int duration = 0;
    int cost = 0;
    int traffic = 0;
    if (!parse_int_token(parts[5], 1, 10000, &distance) || !parse_int_token(parts[6], 1, 10000, &duration) ||
        !parse_int_token(parts[7], 0, 1000000, &cost) || !parse_int_token(parts[8], 0, 100, &traffic)) {
        printf("ERR BAD_INT\n");
        return;
    }
    Route route;
    memset(&route, 0, sizeof(route));
    strcpy(route.id, parts[1]);
    strcpy(route.origin, parts[2]);
    strcpy(route.destination, parts[3]);
    strcpy(route.mode, parts[4]);
    route.distance = distance;
    route.duration = duration;
    route.cost = cost;
    route.traffic = traffic;
    int status = mutation_add(store, history, &route);
    char message[128];
    snprintf(message, sizeof(message), "OK ADD %s", route.id);
    print_status(status, message);
}

static void handle_update(Store *store, History *history, char **parts, int count) {
    if (count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    int duration = 0;
    int cost = 0;
    int traffic = 0;
    if (!parse_int_token(parts[2], 1, 10000, &duration) || !parse_int_token(parts[3], 0, 1000000, &cost) ||
        !parse_int_token(parts[4], 0, 100, &traffic)) {
        printf("ERR BAD_INT\n");
        return;
    }
    int status = mutation_update(store, history, parts[1], duration, cost, traffic);
    char message[128];
    snprintf(message, sizeof(message), "OK UPDATE %s", parts[1]);
    print_status(status, message);
}

static void handle_del(Store *store, History *history, char **parts, int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int status = mutation_delete(store, history, parts[1]);
    char message[128];
    snprintf(message, sizeof(message), "OK DEL %s", parts[1]);
    print_status(status, message);
}

static void handle_query(Store *store, char **parts, int count) {
    if (count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    int max_cost = 0;
    if (!parse_int_token(parts[3], 0, 2000000000, &max_cost)) {
        printf("ERR BAD_INT\n");
        return;
    }
    Route *found[MAX_ROUTES];
    int total = query_select(store, parts[1], parts[2], max_cost, found, MAX_ROUTES);
    printf("ROUTES %d\n", total);
    for (int i = 0; i < total; i += 1) {
        char line[256];
        route_render(found[i], line, sizeof(line));
        printf("%s\n", line);
    }
}

static void handle_schedule(Store *store, char **parts, int count) {
    if (count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    int max_cost = 0;
    int limit = 0;
    if (!parse_int_token(parts[3], 0, 2000000000, &max_cost) || !parse_int_token(parts[4], 1, 20, &limit)) {
        printf("ERR BAD_INT\n");
        return;
    }
    Route *chosen[MAX_ROUTES];
    int total = ranking_top(store, parts[1], parts[2], max_cost, limit, chosen, MAX_ROUTES);
    printf("SCHEDULE %d\n", total);
    for (int i = 0; i < total; i += 1) {
        char line[256];
        ranking_option(i + 1, chosen[i], line, sizeof(line));
        printf("%s\n", line);
    }
}

static void process_line(Store *store, History *history, char **parts, int count) {
    if (count == 0) {
        return;
    }
    if (strcmp(parts[0], "ADD") == 0) {
        handle_add(store, history, parts, count);
    } else if (strcmp(parts[0], "UPDATE") == 0) {
        handle_update(store, history, parts, count);
    } else if (strcmp(parts[0], "DEL") == 0) {
        handle_del(store, history, parts, count);
    } else if (strcmp(parts[0], "QUERY") == 0) {
        handle_query(store, parts, count);
    } else if (strcmp(parts[0], "SCHEDULE") == 0) {
        handle_schedule(store, parts, count);
    } else if (strcmp(parts[0], "UNDO") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        char message[128];
        history_undo(store, history, message, sizeof(message));
        printf("%s\n", message);
    } else if (strcmp(parts[0], "STATS") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (strcmp(parts[1], "ALL") != 0 && !valid_mode(parts[1])) {
            printf("ERR BAD_MODE\n");
            return;
        }
        analytics_print(store, parts[1]);
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
}

int main(void) {
    Store store;
    History history;
    store.count = 0;
    history.top = 0;
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *parts[16];
        int count = tokenize_line(line, parts, 16);
        if (count == 0) {
            continue;
        }
        if (strcmp(parts[0], "QUIT") == 0) {
            break;
        }
        process_line(&store, &history, parts, count);
    }
    return 0;
}
