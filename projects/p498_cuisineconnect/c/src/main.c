/* stdin -> stdout command router for the CuisineConnect engine. */

#include "app.h"

static Store g_store;
static History g_history;
static char *g_tokens[MAX_TOKENS];
static int g_ntok = 0;
static char g_line[2048];

static int handle_create(void) {
    char name[NAME_CAP];
    if (strcmp(g_tokens[0], "RESTAURANT") == 0) {
        int rid = 0;
        int capacity = 0;
        int prep = 0;
        if (g_ntok != 5) {
            err_set("SYNTAX");
            return -1;
        }
        if (parse_bounded(g_tokens[1], 1, 9999, &rid) != 0) {
            return -1;
        }
        if (parse_name(g_tokens[2], name, NAME_CAP) != 0) {
            return -1;
        }
        if (parse_bounded(g_tokens[3], 1, 200, &capacity) != 0) {
            return -1;
        }
        if (parse_bounded(g_tokens[4], 0, 600, &prep) != 0) {
            return -1;
        }
        if (add_restaurant(&g_store, &g_history, rid, name, capacity, prep) != 0) {
            return -1;
        }
        printf("OK RESTAURANT %d\n", rid);
        return 0;
    }
    if (g_ntok != 7) {
        err_set("SYNTAX");
        return -1;
    }
    int did = 0;
    int rid = 0;
    int price = 0;
    int prep = 0;
    if (parse_bounded(g_tokens[1], 1, 99999, &did) != 0) {
        return -1;
    }
    if (parse_bounded(g_tokens[2], 1, 9999, &rid) != 0) {
        return -1;
    }
    if (parse_name(g_tokens[3], name, NAME_CAP) != 0) {
        return -1;
    }
    if (parse_bounded(g_tokens[4], 1, 100000, &price) != 0) {
        return -1;
    }
    if (parse_bounded(g_tokens[5], 1, 240, &prep) != 0) {
        return -1;
    }
    if (check_diet(g_tokens[6]) != 0) {
        return -1;
    }
    if (add_dish(&g_store, &g_history, did, rid, name, price, prep, g_tokens[6]) != 0) {
        return -1;
    }
    printf("OK DISH %d\n", did);
    return 0;
}

static int handle_order(void) {
    int oid = 0;
    int rid = 0;
    int slot = 0;
    int count = 0;
    int dish_ids[MAX_LINES];
    int qtys[MAX_LINES];
    int i = 0;
    if (g_ntok < 7) {
        err_set("SYNTAX");
        return -1;
    }
    if (parse_bounded(g_tokens[1], 1, 999999, &oid) != 0) {
        return -1;
    }
    if (parse_bounded(g_tokens[2], 1, 9999, &rid) != 0) {
        return -1;
    }
    if (parse_slot(g_tokens[3], &slot) != 0) {
        return -1;
    }
    if (check_mode(g_tokens[4]) != 0) {
        return -1;
    }
    if (parse_bounded(g_tokens[5], 1, 5, &count) != 0) {
        return -1;
    }
    if (count != g_ntok - 6) {
        err_set("SYNTAX");
        return -1;
    }
    while (i < count) {
        if (parse_pair(g_tokens[i + 6], &dish_ids[i], &qtys[i]) != 0) {
            return -1;
        }
        i += 1;
    }
    if (add_order(&g_store, &g_history, oid, rid, slot, g_tokens[4], dish_ids, qtys, count) != 0) {
        return -1;
    }
    printf("OK ORDER %d\n", oid);
    return 0;
}

static int handle_mutation(void) {
    char kind[CODE_CAP];
    if (strcmp(g_tokens[0], "UNDO") == 0) {
        int target = 0;
        if (g_ntok != 1) {
            err_set("SYNTAX");
            return -1;
        }
        if (history_undo(&g_history, &g_store, kind, &target) != 0) {
            return -1;
        }
        printf("OK UNDO %s %d\n", kind, target);
        return 0;
    }
    if (g_ntok != 3 && strcmp(g_tokens[0], "DEL") != 0) {
        err_set("SYNTAX");
        return -1;
    }
    if (strcmp(g_tokens[0], "DEL") == 0) {
        int oid = 0;
        if (g_ntok != 2) {
            err_set("SYNTAX");
            return -1;
        }
        if (parse_bounded(g_tokens[1], 1, 999999, &oid) != 0) {
            return -1;
        }
        if (cancel_order(&g_store, &g_history, oid) != 0) {
            return -1;
        }
        printf("OK DEL %d\n", oid);
        return 0;
    }
    if (strcmp(g_tokens[0], "CUSTOM") == 0) {
        int oid = 0;
        if (parse_bounded(g_tokens[1], 1, 999999, &oid) != 0) {
            return -1;
        }
        if (custom_index(g_tokens[2]) < 0) {
            err_set("ARG");
            return -1;
        }
        if (apply_custom(&g_store, &g_history, oid, g_tokens[2]) != 0) {
            return -1;
        }
        printf("OK CUSTOM %d %s\n", oid, g_tokens[2]);
        return 0;
    }
    int oid = 0;
    int slot = 0;
    if (parse_bounded(g_tokens[1], 1, 999999, &oid) != 0) {
        return -1;
    }
    if (parse_slot(g_tokens[2], &slot) != 0) {
        return -1;
    }
    if (schedule_order(&g_store, &g_history, oid, slot) != 0) {
        return -1;
    }
    printf("OK SCHEDULE %d %d\n", oid, slot);
    return 0;
}

static int handle_query(void) {
    char status[CODE_CAP];
    if (strcmp(g_tokens[0], "MENU") == 0) {
        int rid = 0;
        if (g_ntok != 2) {
            err_set("SYNTAX");
            return -1;
        }
        if (parse_bounded(g_tokens[1], 1, 9999, &rid) != 0) {
            return -1;
        }
        menu_report(&g_store, rid);
        return err_active() ? -1 : 0;
    }
    if (strcmp(g_tokens[0], "ORDERS") == 0) {
        int rid = 0;
        if (g_ntok != 3) {
            err_set("SYNTAX");
            return -1;
        }
        if (parse_bounded(g_tokens[1], 1, 9999, &rid) != 0) {
            return -1;
        }
        if (parse_status_filter(g_tokens[2], status, CODE_CAP) != 0) {
            return -1;
        }
        orders_report(&g_store, rid, status);
        return err_active() ? -1 : 0;
    }
    if (strcmp(g_tokens[0], "RANK") == 0) {
        int rid = 0;
        int k = 0;
        if (g_ntok != 3) {
            err_set("SYNTAX");
            return -1;
        }
        if (parse_bounded(g_tokens[1], 1, 9999, &rid) != 0) {
            return -1;
        }
        if (parse_bounded(g_tokens[2], 1, 500, &k) != 0) {
            return -1;
        }
        rank_report(&g_store, rid, k);
        return err_active() ? -1 : 0;
    }
    if (g_ntok > 2) {
        err_set("SYNTAX");
        return -1;
    }
    if (g_ntok == 2) {
        int rid = 0;
        if (parse_bounded(g_tokens[1], 1, 9999, &rid) != 0) {
            return -1;
        }
        stats_report(&g_store, rid, 1);
        return err_active() ? -1 : 0;
    }
    stats_report(&g_store, 0, 0);
    return err_active() ? -1 : 0;
}

static int is_verb(const char *verb, const char *const *names, int count) {
    int i = 0;
    while (i < count) {
        if (strcmp(verb, names[i]) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

static int dispatch(void) {
    static const char *const create_verbs[2] = {"RESTAURANT", "DISH"};
    static const char *const mutate_verbs[4] = {"CUSTOM", "SCHEDULE", "DEL", "UNDO"};
    static const char *const query_verbs[4] = {"MENU", "ORDERS", "RANK", "STATS"};
    if (is_verb(g_tokens[0], create_verbs, 2)) {
        return handle_create();
    }
    if (strcmp(g_tokens[0], "ORDER") == 0) {
        return handle_order();
    }
    if (is_verb(g_tokens[0], mutate_verbs, 4)) {
        return handle_mutation();
    }
    if (is_verb(g_tokens[0], query_verbs, 4)) {
        return handle_query();
    }
    err_set("UNKNOWN");
    return -1;
}

int main(void) {
    while (fgets(g_line, (int)sizeof(g_line), stdin) != NULL) {
        err_reset();
        g_ntok = tokenize(g_line, g_tokens, MAX_TOKENS);
        if (g_ntok <= 0) {
            continue;
        }
        if (strcmp(g_tokens[0], "QUIT") == 0) {
            return 0;
        }
        if (dispatch() != 0) {
            if (g_err[0] == '\0') {
                err_set("SYNTAX");
            }
            printf("ERR %s\n", g_err);
        }
    }
    return 0;
}
