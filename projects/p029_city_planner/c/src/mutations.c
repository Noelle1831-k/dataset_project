#include "app.h"

int do_init(char **args, int argc, City *city) {
    int w = 0;
    int h = 0;
    int budget = 0;
    int tax = 0;
    if (argc != 4) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!parse_int_strict(args[0], &w) || !parse_int_strict(args[1], &h)) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!parse_int_strict(args[2], &budget) || !parse_int_strict(args[3], &tax)) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!in_range(w, 1, MAX_DIM) || !in_range(h, 1, MAX_DIM)) {
        printf("ERR RANGE\n");
        return 0;
    }
    if (!in_range(budget, 0, MAX_BUDGET) || !in_range(tax, 0, 10000)) {
        printf("ERR RANGE\n");
        return 0;
    }
    city_init(city, w, h, (long long)budget, tax);
    printf("OK %d %d %d %d\n", w, h, budget, tax);
    return 1;
}

int do_build(City *c, char **args, int argc) {
    int type = 0;
    int x = 0;
    int y = 0;
    int level = 1;
    long long cost = 0;
    Building *item = NULL;
    if (argc < 3 || argc > 4) {
        printf("ERR ARGS\n");
        return 0;
    }
    type = parse_type(args[0]);
    if (type < 0) {
        printf("ERR TYPE\n");
        return 0;
    }
    if (!parse_int_strict(args[1], &x) || !parse_int_strict(args[2], &y)) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (argc == 4 && !parse_int_strict(args[3], &level)) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!in_range(x, 0, c->w - 1) || !in_range(y, 0, c->h - 1)) {
        printf("ERR RANGE\n");
        return 0;
    }
    if (!in_range(level, 1, MAX_LEVEL)) {
        printf("ERR RANGE\n");
        return 0;
    }
    if (type == TYPE_ROAD && level != 1) {
        printf("ERR LEVEL\n");
        return 0;
    }
    if (city_cell(c, x, y) != 0) {
        printf("ERR OCCUPIED\n");
        return 0;
    }
    if (c->count >= MAX_BUILDINGS) {
        printf("ERR CAP\n");
        return 0;
    }
    cost = (long long)COST[type] * level;
    if (c->budget < cost) {
        printf("ERR BUDGET\n");
        return 0;
    }
    c->budget = c->budget - cost;
    item = city_add(c, type, x, y, level);
    if (item == NULL) {
        printf("ERR CAP\n");
        return 0;
    }
    printf("OK %d %lld %lld\n", item->id, cost, c->budget);
    return 1;
}

int do_upgrade(City *c, char **args, int argc) {
    int bid = 0;
    int next_level = 0;
    long long cost = 0;
    Building *item = NULL;
    if (argc != 1) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!parse_int_strict(args[0], &bid)) {
        printf("ERR ARGS\n");
        return 0;
    }
    item = city_find(c, bid);
    if (item == NULL) {
        printf("ERR NOENT\n");
        return 0;
    }
    if (item->type == TYPE_ROAD || item->level >= MAX_LEVEL) {
        printf("ERR LEVEL\n");
        return 0;
    }
    next_level = item->level + 1;
    cost = (long long)COST[item->type] * next_level;
    if (c->budget < cost) {
        printf("ERR BUDGET\n");
        return 0;
    }
    c->budget = c->budget - cost;
    item->level = next_level;
    printf("OK %d %d %lld %lld\n", bid, next_level, cost, c->budget);
    return 1;
}

int do_demolish(City *c, char **args, int argc) {
    int bid = 0;
    long long refund = 0;
    Building *item = NULL;
    if (argc != 1) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (!parse_int_strict(args[0], &bid)) {
        printf("ERR ARGS\n");
        return 0;
    }
    item = city_find(c, bid);
    if (item == NULL) {
        printf("ERR NOENT\n");
        return 0;
    }
    refund = ((long long)COST[item->type] * item->level) / 2;
    c->budget = c->budget + refund;
    city_remove(c, bid);
    printf("OK %d %lld %lld\n", bid, refund, c->budget);
    return 1;
}

int do_step(City *c, char **args, int argc) {
    int count = 1;
    int round = 0;
    Metrics last;
    long long net = 0;
    memset(&last, 0, sizeof(last));
    if (argc > 1) {
        printf("ERR ARGS\n");
        return 0;
    }
    if (argc == 1) {
        if (!parse_int_strict(args[0], &count)) {
            printf("ERR ARGS\n");
            return 0;
        }
        if (!in_range(count, 1, 1000)) {
            printf("ERR RANGE\n");
            return 0;
        }
    }
    while (round < count) {
        int *dist = road_distances(c);
        compute_metrics(c, dist, &last);
        free(dist);
        net = last.rev - last.upk;
        c->budget = c->budget + net;
        if (c->budget < 0) {
            c->budget = 0;
        }
        c->total_rev = c->total_rev + last.rev;
        c->total_upk = c->total_upk + last.upk;
        c->tick = c->tick + 1;
        round = round + 1;
    }
    printf("TICK %d POP %lld JOBS %lld EMP %lld HAP %lld", c->tick, last.pop,
           last.jobs, last.emp, last.happy);
    printf(" REV %lld UPK %lld NET %lld BUDGET %lld\n", last.rev, last.upk, net,
           c->budget);
    return 1;
}
