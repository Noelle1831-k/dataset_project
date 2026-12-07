#include "app.h"

static int read_field(const char *field, long long *low, long long *high) {
    if (strcmp(field, "distance") == 0) {
        *low = 1;
        *high = 10000;
        return 1;
    }
    if (strcmp(field, "minutes") == 0) {
        *low = 1;
        *high = 100000;
        return 1;
    }
    if (strcmp(field, "cost") == 0) {
        *low = 0;
        *high = 10000000;
        return 1;
    }
    if (strcmp(field, "traffic") == 0) {
        *low = 0;
        *high = 100;
        return 1;
    }
    return 0;
}

static void apply_field(Route *route, const char *field, long long value) {
    if (strcmp(field, "distance") == 0) {
        route->distance = value;
    } else if (strcmp(field, "minutes") == 0) {
        route->minutes = value;
    } else if (strcmp(field, "cost") == 0) {
        route->cost = value;
    } else {
        route->traffic = value;
    }
}

void add_route(Store *store, History *history,
               char (*tokens)[TOKEN_LEN], int count) {
    Route route;
    if (!parse_route_args(tokens, count, &route)) {
        puts("ERR ARG");
        return;
    }
    if (store_find(store, route.rid) != NULL) {
        puts("ERR DUP_ID");
        return;
    }
    if (!store_has_capacity(store)) {
        puts("ERR FULL");
        return;
    }
    store_insert(store, &route);
    history_record(history, "ADD", NULL, &route);
    printf("OK ADD %d\n", route.rid);
}

void update_route(Store *store, History *history,
                  char (*tokens)[TOKEN_LEN], int count) {
    if (count != 4) {
        puts("ERR ARG");
        return;
    }
    long long rid = 0;
    if (!parse_range(tokens[1], 1, 999999, &rid)) {
        puts("ERR ARG");
        return;
    }
    long long low = 0;
    long long high = 0;
    if (!read_field(tokens[2], &low, &high)) {
        puts("ERR FIELD");
        return;
    }
    long long value = 0;
    if (!parse_range(tokens[3], low, high, &value)) {
        puts("ERR RANGE");
        return;
    }
    Route *route = store_find(store, (int)rid);
    if (route == NULL) {
        puts("ERR NOT_FOUND");
        return;
    }
    Route before = *route;
    apply_field(route, tokens[2], value);
    history_record(history, "UPDATE", &before, route);
    printf("OK UPDATE %lld\n", rid);
}

void delete_route(Store *store, History *history,
                  char (*tokens)[TOKEN_LEN], int count) {
    if (count != 2) {
        puts("ERR ARG");
        return;
    }
    long long rid = 0;
    if (!parse_range(tokens[1], 1, 999999, &rid)) {
        puts("ERR ARG");
        return;
    }
    Route *route = store_find(store, (int)rid);
    if (route == NULL) {
        puts("ERR NOT_FOUND");
        return;
    }
    Route before = *route;
    store_remove(store, (int)rid);
    history_record(history, "DEL", &before, NULL);
    printf("OK DEL %lld\n", rid);
}
