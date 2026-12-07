#include "common.h"

static const char *const ORDER_LIST[] = { "ASC", "DESC" };

void router_init(Router *router) {
    reg_init(&router->reg);
    jrn_init(&router->jrn);
    ops_attach(&router->engine, &router->reg, &router->jrn);
}

static void err_print(const char *err) {
    printf("ERR %s\n", err);
}

static void cmd_register(Router *router, const Request *req) {
    char err[ERR_CAP];
    char name[TRIP_TEXT_CAP];
    char route[TRIP_TEXT_CAP];
    int64_t id = 0;
    int64_t dist = 0;
    int64_t mins = 0;
    int64_t budget = 0;
    Trip trip;
    if (lex_req_int(req, "id", &id, err) != ST_OK) {
        err_print(err);
        return;
    }
    if (lex_req_word(req, "name", name, sizeof(name), err) != ST_OK) {
        err_print(err);
        return;
    }
    if (lex_req_word(req, "route", route, sizeof(route), err) != ST_OK) {
        err_print(err);
        return;
    }
    if (lex_req_int(req, "dist", &dist, err) != ST_OK) {
        err_print(err);
        return;
    }
    if (lex_req_int(req, "mins", &mins, err) != ST_OK) {
        err_print(err);
        return;
    }
    if (lex_req_int(req, "budget", &budget, err) != ST_OK) {
        err_print(err);
        return;
    }
    if (ops_register(&router->engine, id, name, route, dist, mins, budget, &trip, err) != ST_OK) {
        err_print(err);
        return;
    }
    printf("OK REGISTER id=%" PRId64 " score=%" PRId64 "\n", trip.id, trip.score);
}

static void cmd_update(Router *router, const Request *req) {
    char err[ERR_CAP];
    int64_t id = 0;
    TripPatch patch;
    Trip trip;
    int status_count = 0;
    const char *const *statuses = dom_statuses(&status_count);
    memset(&patch, 0, sizeof(TripPatch));
    if (lex_req_int(req, "id", &id, err) != ST_OK) {
        err_print(err);
        return;
    }
    if (lex_has(req, "dist")) {
        if (lex_opt_int(req, "dist", 0, &patch.dist, err) != ST_OK) {
            err_print(err);
            return;
        }
        patch.has_dist = true;
    }
    if (lex_has(req, "mins")) {
        if (lex_opt_int(req, "mins", 0, &patch.mins, err) != ST_OK) {
            err_print(err);
            return;
        }
        patch.has_mins = true;
    }
    if (lex_has(req, "budget")) {
        if (lex_opt_int(req, "budget", 0, &patch.budget, err) != ST_OK) {
            err_print(err);
            return;
        }
        patch.has_budget = true;
    }
    if (lex_has(req, "route")) {
        if (lex_opt_word(req, "route", patch.route, sizeof(patch.route), err) != ST_OK) {
            err_print(err);
            return;
        }
        patch.has_route = true;
    }
    if (lex_has(req, "status")) {
        if (lex_req_enum(req, "status", statuses, status_count, patch.status,
                         sizeof(patch.status), err) != ST_OK) {
            err_print(err);
            return;
        }
        patch.has_status = true;
    }
    if (ops_update(&router->engine, id, &patch, &trip, err) != ST_OK) {
        err_print(err);
        return;
    }
    printf("OK UPDATE id=%" PRId64 " status=%s score=%" PRId64 "\n", trip.id, trip.status,
           trip.score);
}

static void cmd_remove(Router *router, const Request *req) {
    char err[ERR_CAP];
    int64_t id = 0;
    Trip trip;
    if (lex_req_int(req, "id", &id, err) != ST_OK) {
        err_print(err);
        return;
    }
    if (ops_remove(&router->engine, id, &trip, err) != ST_OK) {
        err_print(err);
        return;
    }
    printf("OK REMOVE id=%" PRId64 "\n", trip.id);
}

static void cmd_rollback(Router *router, const Request *req) {
    char err[ERR_CAP];
    int64_t steps = 1;
    int applied;
    if (lex_opt_int(req, "steps", 1, &steps, err) != ST_OK) {
        err_print(err);
        return;
    }
    if (steps < 0) {
        err_print("BAD_STEPS");
        return;
    }
    applied = ops_rollback(&router->engine, steps);
    printf("ROLLBACK ok=%d depth=%d\n", applied, jrn_depth(&router->jrn));
}

static void cmd_filter(Router *router, const Request *req) {
    char err[ERR_CAP];
    const Trip *found[MAX_TRIPS];
    char route[TRIP_TEXT_CAP];
    char status[STATUS_CAP];
    char order[16];
    char buf[OUT_CAP];
    bool has_route = lex_has(req, "route");
    bool has_min = lex_has(req, "min");
    bool has_max = lex_has(req, "max");
    bool has_status = lex_has(req, "status");
    int status_count = 0;
    const char *const *statuses = dom_statuses(&status_count);
    int64_t low = 0;
    int64_t high = 0;
    int count;
    int i;
    if (has_route && lex_opt_word(req, "route", route, sizeof(route), err) != ST_OK) {
        err_print(err);
        return;
    }
    if (has_min && lex_opt_int(req, "min", 0, &low, err) != ST_OK) {
        err_print(err);
        return;
    }
    if (has_max && lex_opt_int(req, "max", 0, &high, err) != ST_OK) {
        err_print(err);
        return;
    }
    if (has_status &&
        lex_req_enum(req, "status", statuses, status_count, status, sizeof(status), err) != ST_OK) {
        err_print(err);
        return;
    }
    if (lex_opt_enum(req, "order", ORDER_LIST, 2, "ASC", order, sizeof(order), err) != ST_OK) {
        err_print(err);
        return;
    }
    if (has_min && (low < 0 || low > MAX_BPS)) {
        err_print("BAD_RANGE");
        return;
    }
    if (has_max && (high < 0 || high > MAX_BPS)) {
        err_print("BAD_RANGE");
        return;
    }
    if (has_min && has_max && low > high) {
        err_print("BAD_RANGE");
        return;
    }
    count = srch_filter(&router->reg, has_route, route, has_min, low, has_max, high, has_status,
                        status, strcmp(order, "DESC") == 0, found, MAX_TRIPS);
    printf("FILTER count=%d\n", count);
    for (i = 0; i < count; i++) {
        met_render_trip(found[i], buf, sizeof(buf));
        printf("%s\n", buf);
    }
}

static void cmd_leaderboard(Router *router, const Request *req) {
    char err[ERR_CAP];
    const Trip *ranked[MAX_TRIPS];
    char route[TRIP_TEXT_CAP];
    char status[STATUS_CAP];
    char buf[OUT_CAP];
    bool has_route = lex_has(req, "route");
    bool has_status = lex_has(req, "status");
    int status_count = 0;
    const char *const *statuses = dom_statuses(&status_count);
    int64_t k = 5;
    int count;
    int i;
    if (lex_opt_int(req, "k", 5, &k, err) != ST_OK) {
        err_print(err);
        return;
    }
    if (k < 0) {
        err_print("BAD_K");
        return;
    }
    if (has_route && lex_opt_word(req, "route", route, sizeof(route), err) != ST_OK) {
        err_print(err);
        return;
    }
    if (has_status &&
        lex_req_enum(req, "status", statuses, status_count, status, sizeof(status), err) != ST_OK) {
        err_print(err);
        return;
    }
    count = srch_topk(&router->reg, k, has_route, route, has_status, status, ranked, MAX_TRIPS);
    printf("LEADERBOARD count=%d\n", count);
    for (i = 0; i < count; i++) {
        met_render_rank((int64_t)(i + 1), ranked[i], buf, sizeof(buf));
        printf("%s\n", buf);
    }
}

static void cmd_report(Router *router, const Request *req) {
    ReportStats stats;
    char buf[OUT_CAP];
    (void)req;
    met_compute(&router->reg, &stats);
    met_render_report(&stats, buf, sizeof(buf));
    printf("%s\n", buf);
}

static void cmd_inspect(Router *router, const Request *req) {
    char err[ERR_CAP];
    char buf[OUT_CAP];
    int64_t id = 0;
    const Trip *trip;
    if (lex_req_int(req, "id", &id, err) != ST_OK) {
        err_print(err);
        return;
    }
    trip = reg_get(&router->reg, id);
    if (trip == NULL) {
        err_print("NOT_FOUND");
        return;
    }
    met_render_inspect(trip, jrn_depth(&router->jrn), buf, sizeof(buf));
    printf("%s\n", buf);
}

void router_handle(Router *router, const Request *req, bool *stop) {
    *stop = false;
    if (strcmp(req->verb, "EXIT") == 0 || strcmp(req->verb, "QUIT") == 0) {
        *stop = true;
        return;
    }
    if (strcmp(req->verb, "REGISTER") == 0) {
        cmd_register(router, req);
        return;
    }
    if (strcmp(req->verb, "UPDATE") == 0) {
        cmd_update(router, req);
        return;
    }
    if (strcmp(req->verb, "REMOVE") == 0) {
        cmd_remove(router, req);
        return;
    }
    if (strcmp(req->verb, "ROLLBACK") == 0) {
        cmd_rollback(router, req);
        return;
    }
    if (strcmp(req->verb, "FILTER") == 0) {
        cmd_filter(router, req);
        return;
    }
    if (strcmp(req->verb, "LEADERBOARD") == 0) {
        cmd_leaderboard(router, req);
        return;
    }
    if (strcmp(req->verb, "REPORT") == 0) {
        cmd_report(router, req);
        return;
    }
    if (strcmp(req->verb, "INSPECT") == 0) {
        cmd_inspect(router, req);
        return;
    }
    err_print("UNKNOWN_CMD");
}

int run_stream(FILE *in) {
    Router *router;
    char line[LINE_CAP];
    bool stop = false;
    router = (Router *)calloc(1, sizeof(Router));
    if (router == NULL) {
        return 1;
    }
    router_init(router);
    while (!stop && fgets(line, sizeof(line), in) != NULL) {
        Request req;
        char err[ERR_CAP];
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[len - 1] = '\0';
            len -= 1;
        }
        if (lex_split(line, &req, err) != ST_OK) {
            err_print(err);
            continue;
        }
        if (req.blank) {
            continue;
        }
        router_handle(router, &req, &stop);
    }
    free(router);
    return 0;
}

int main(void) {
    return run_stream(stdin);
}
