#include "app.h"

int count_mode(Store *st, const char *mode);

static int handle_add(Store *st, char **args, int argc) {
    const char *id = NULL;
    const char *name = NULL;
    const char *mode = NULL;
    int start = 0;
    int end = 0;
    int dist = 0;
    int cost = 0;
    if (!require_args(argc, 7)) {
        return 0;
    }
    id = parse_id(args[0]);
    if (id == NULL) {
        return 0;
    }
    name = parse_name(args[1]);
    if (name == NULL) {
        return 0;
    }
    mode = parse_mode(args[2]);
    if (mode == NULL) {
        return 0;
    }
    if (!parse_int(args[3], 0, START_LIMIT, &start)) {
        return 0;
    }
    if (!parse_int(args[4], 0, START_LIMIT, &end)) {
        return 0;
    }
    if (!parse_int(args[5], 1, DIST_LIMIT, &dist)) {
        return 0;
    }
    if (!parse_int(args[6], 0, COST_LIMIT, &cost)) {
        return 0;
    }
    return add_leg(st, id, name, mode, start, end, dist, cost);
}

static int handle_update(Store *st, char **args, int argc) {
    const char *id = NULL;
    const char *field = NULL;
    if (!require_args(argc, 3)) {
        return 0;
    }
    id = parse_id(args[0]);
    if (id == NULL) {
        return 0;
    }
    field = parse_field(args[1]);
    if (field == NULL) {
        return 0;
    }
    return update_leg(st, id, field, args[2]);
}

static int handle_get(Store *st, char **args, int argc) {
    const char *id = NULL;
    if (!require_args(argc, 1)) {
        return 0;
    }
    id = parse_id(args[0]);
    if (id == NULL) {
        return 0;
    }
    return get_route(st, id);
}

static int handle_list(Store *st, char **args, int argc) {
    const char *mode = NULL;
    int max_cost = -1;
    int value = 0;
    int wild = 0;
    if (!require_args(argc, 2)) {
        return 0;
    }
    if (strcmp(args[0], "*") != 0) {
        mode = parse_mode(args[0]);
        if (mode == NULL) {
            return 0;
        }
    }
    if (!parse_optional_int(args[1], 0, COST_LIMIT, &value, &wild)) {
        return 0;
    }
    max_cost = wild ? -1 : value;
    return list_routes(st, mode, max_cost);
}

static int handle_rank(Store *st, char **args, int argc) {
    int k = 0;
    const char *key = NULL;
    if (!require_args(argc, 2)) {
        return 0;
    }
    if (!parse_int(args[0], 1, K_LIMIT, &k)) {
        return 0;
    }
    key = parse_key(args[1]);
    if (key == NULL) {
        return 0;
    }
    return rank_routes(st, k, key);
}

static int handle_plan(Store *st, char **args, int argc) {
    int win_start = 0;
    int win_end = 0;
    if (!require_args(argc, 2)) {
        return 0;
    }
    if (!parse_int(args[0], 0, START_LIMIT, &win_start)) {
        return 0;
    }
    if (!parse_int(args[1], 0, START_LIMIT, &win_end)) {
        return 0;
    }
    if (win_end < win_start) {
        return app_error_code("ARG");
    }
    return plan_trip(st, win_start, win_end);
}

int dispatch(Store *st, const char *cmd, char **args, int argc) {
    const char *id = NULL;
    if (strcmp(cmd, "ADD") == 0) {
        return handle_add(st, args, argc);
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        return handle_update(st, args, argc);
    }
    if (strcmp(cmd, "DEL") == 0) {
        if (!require_args(argc, 1)) {
            return 0;
        }
        id = parse_id(args[0]);
        if (id == NULL) {
            return 0;
        }
        return delete_leg(st, id);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (!require_args(argc, 0)) {
            return 0;
        }
        return undo_last(st);
    }
    if (strcmp(cmd, "GET") == 0) {
        return handle_get(st, args, argc);
    }
    if (strcmp(cmd, "LIST") == 0) {
        return handle_list(st, args, argc);
    }
    if (strcmp(cmd, "RANK") == 0) {
        return handle_rank(st, args, argc);
    }
    if (strcmp(cmd, "PLAN") == 0) {
        return handle_plan(st, args, argc);
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (!require_args(argc, 0)) {
            return 0;
        }
        return stats_report(st);
    }
    return app_error_code("SYNTAX");
}

static void upper_copy(char *dst, size_t cap, const char *src) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

int main(void) {
    static Store store;
    char line[LINE_MAX_BYTES];
    char command[32];
    char *tokens[TOKEN_MAX];
    int argc = 0;
    store.count = 0;
    store.hist_count = 0;
    store.sequence = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        argc = tokenize(line, tokens, TOKEN_MAX);
        if (argc == 0) {
            continue;
        }
        upper_copy(command, sizeof(command), tokens[0]);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        app_clear_error();
        if (!dispatch(&store, command, tokens + 1, argc - 1)) {
            printf("ERR %s\n", app_error());
        }
    }
    return 0;
}
