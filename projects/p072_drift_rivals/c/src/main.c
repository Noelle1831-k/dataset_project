#include "app.h"

/* Command router and stdin -> stdout execution loop. */

static const char *cmd_init(World *w, History *h, char **args, int n) {
    long long base = 0;
    long long segments = 0;
    if (n != 2) {
        return "BAD_SYNTAX";
    }
    if (!to_int(args[0], &base) || !in_range(base, 1, 1000)) {
        return "BAD_ARG";
    }
    if (!to_int(args[1], &segments) || !in_range(segments, 1, 64)) {
        return "RANGE";
    }
    world_reset(w, (int)base, (int)segments);
    hist_clear(h);
    printf("OK INIT base=%lld segments=%lld\n", base, segments);
    return NULL;
}

static const char *cmd_add(World *w, History *h, char **args, int n) {
    long long cid = 0;
    long long grip = 0;
    long long power = 0;
    Car *car;
    if (n != 4) {
        return "BAD_SYNTAX";
    }
    if (!to_int(args[0], &cid) || !in_range(cid, 1, 100000)) {
        return "BAD_ARG";
    }
    if (!is_name(args[1])) {
        return "BAD_ARG";
    }
    if (!to_int(args[2], &grip) || !to_int(args[3], &power)) {
        return "RANGE";
    }
    if (!in_range(grip, 1, 100) || !in_range(power, 1, 100)) {
        return "RANGE";
    }
    if (world_find(w, (int)cid) != NULL) {
        return "DUP_ID";
    }
    hist_push(h, w);
    car = world_add(w, (int)cid, args[1], (int)grip, (int)power);
    if (car == NULL) {
        return "BAD_STATE";
    }
    printf("OK ADD_CAR %lld\n", cid);
    return NULL;
}

static const char *cmd_run(World *w, History *h, char **args, int n) {
    long long cid = 0;
    long long speed = 0;
    long long entry = 0;
    long long drift = 0;
    Car *car;
    RunResult result;
    if (n != 4) {
        return "BAD_SYNTAX";
    }
    if (!to_int(args[0], &cid)) {
        return "BAD_ARG";
    }
    car = world_find(w, (int)cid);
    if (car == NULL) {
        return "NO_CAR";
    }
    if (!to_int(args[1], &speed) || !to_int(args[2], &entry)
            || !to_int(args[3], &drift)) {
        return "RANGE";
    }
    if (!in_range(speed, 1, 300)) {
        return "RANGE";
    }
    if (!in_range(entry, 0, 100)) {
        return "RANGE";
    }
    if (!in_range(drift, 0, 100)) {
        return "RANGE";
    }
    hist_push(h, w);
    result = simulate_run(w, car, (int)speed, (int)entry, (int)drift);
    printf("OK RUN %lld score=%lld best=%lld damage=%d combo=%lld\n",
           cid, result.score, result.best, result.damage, result.combo);
    return NULL;
}

static const char *cmd_upgrade(World *w, History *h, char **args, int n) {
    long long cid = 0;
    long long dg = 0;
    long long dp = 0;
    Car *car;
    if (n != 3) {
        return "BAD_SYNTAX";
    }
    if (!to_int(args[0], &cid)) {
        return "BAD_ARG";
    }
    car = world_find(w, (int)cid);
    if (car == NULL) {
        return "NO_CAR";
    }
    if (!to_int(args[1], &dg) || !to_int(args[2], &dp)) {
        return "RANGE";
    }
    if (!in_range(dg, -10, 10) || !in_range(dp, -10, 10)) {
        return "RANGE";
    }
    hist_push(h, w);
    apply_upgrade(car, (int)dg, (int)dp);
    printf("OK UPGRADE %lld grip=%d power=%d\n", cid, car->grip, car->power);
    return NULL;
}

static const char *cmd_undo(World *w, History *h, char **args, int n) {
    long long k = 0;
    if (n != 1) {
        return "BAD_SYNTAX";
    }
    if (!to_int(args[0], &k) || !in_range(k, 1, 2000)) {
        return "RANGE";
    }
    if (k > (long long)hist_depth(h)) {
        return "BAD_STATE";
    }
    hist_rollback(h, w, (int)k);
    printf("OK UNDO %lld\n", k);
    return NULL;
}

static const char *cmd_query(World *w, History *h, char **args, int n) {
    (void)h;
    long long limit = 0;
    long long cid = 0;
    const Car *car;
    char buffer[256];
    if (n == 2 && strcmp(args[0], "rank") == 0) {
        if (!to_int(args[1], &limit) || !in_range(limit, 1, 100)) {
            return "LIMIT";
        }
        print_listing(w, (int)limit);
        return NULL;
    }
    if (n != 1) {
        return "BAD_SYNTAX";
    }
    if (!to_int(args[0], &cid)) {
        return "BAD_ARG";
    }
    car = world_find_const(w, (int)cid);
    if (car == NULL) {
        return "NO_CAR";
    }
    car_line(car, buffer, sizeof(buffer));
    printf("%s\n", buffer);
    return NULL;
}

static const char *cmd_rank(World *w, History *h, char **args, int n) {
    (void)h;
    long long limit = 0;
    if (n != 1) {
        return "BAD_SYNTAX";
    }
    if (!to_int(args[0], &limit) || !in_range(limit, 1, 100)) {
        return "LIMIT";
    }
    print_listing(w, (int)limit);
    return NULL;
}

static const char *cmd_stats(World *w, History *h, char **args, int n) {
    (void)h;
    (void)args;
    (void)h;
    Stats report;
    char buffer[256];
    if (n != 0) {
        return "BAD_SYNTAX";
    }
    build_stats(w, &report);
    stats_line(&report, buffer, sizeof(buffer));
    printf("%s\n", buffer);
    return NULL;
}

static const char *cmd_state(World *w, History *h, char **args, int n) {
    (void)h;
    (void)args;
    (void)h;
    if (n != 0) {
        return "BAD_SYNTAX";
    }
    printf("STATE base=%d segments=%d cars=%d runs=%lld\n", w->base,
           w->segments, w->count, w->runs);
    print_car_lines(w);
    return NULL;
}

static const char *handle(World *w, History *h, char **toks, int n) {
    const char *name = toks[0];
    int argc = n - 1;
    char **argv = toks + 1;
    if (strcmp(name, "QUIT") == 0) {
        return "QUIT";
    }
    if (strcmp(name, "INIT") == 0) {
        return cmd_init(w, h, argv, argc);
    }
    int known = strcmp(name, "ADD_CAR") == 0 || strcmp(name, "RUN") == 0
        || strcmp(name, "UPGRADE") == 0 || strcmp(name, "UNDO") == 0
        || strcmp(name, "QUERY") == 0 || strcmp(name, "RANK") == 0
        || strcmp(name, "STATS") == 0 || strcmp(name, "STATE") == 0;
    if (!known) {
        return "BAD_SYNTAX";
    }
    if (!w->inited) {
        return "NO_INIT";
    }
    if (strcmp(name, "ADD_CAR") == 0) {
        return cmd_add(w, h, argv, argc);
    }
    if (strcmp(name, "RUN") == 0) {
        return cmd_run(w, h, argv, argc);
    }
    if (strcmp(name, "UPGRADE") == 0) {
        return cmd_upgrade(w, h, argv, argc);
    }
    if (strcmp(name, "UNDO") == 0) {
        return cmd_undo(w, h, argv, argc);
    }
    if (strcmp(name, "QUERY") == 0) {
        return cmd_query(w, h, argv, argc);
    }
    if (strcmp(name, "RANK") == 0) {
        return cmd_rank(w, h, argv, argc);
    }
    if (strcmp(name, "STATS") == 0) {
        return cmd_stats(w, h, argv, argc);
    }
    if (strcmp(name, "STATE") == 0) {
        return cmd_state(w, h, argv, argc);
    }
    return "BAD_SYNTAX";
}

static World g_world;
static History g_hist;

int main(void) {
    char line[4096];
    char *toks[MAX_TOKENS];
    world_init(&g_world);
    hist_clear(&g_hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int n;
        const char *code;
        line[strcspn(line, "\r\n")] = '\0';
        n = split_tokens(line, toks, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        code = handle(&g_world, &g_hist, toks, n);
        if (code == NULL) {
            continue;
        }
        if (strcmp(code, "QUIT") == 0) {
            printf("OK BYE\n");
            break;
        }
        printf("ERR %s\n", code);
    }
    return 0;
}
