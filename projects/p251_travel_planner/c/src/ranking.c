#include "app.h"

typedef struct {
    Route *items;
    int count;
    int capacity;
} RouteList;

static long long eff_mins(const Leg *leg) {
    long long span = (long long)leg->mins * (10000LL + (long long)leg->traffic);
    return span / 10000LL;
}

static void weights_for(const char *pref, long long *weight_min, long long *weight_cost) {
    if (strcmp(pref, "FAST") == 0) {
        *weight_min = 1000;
        *weight_cost = 1;
    } else if (strcmp(pref, "CHEAP") == 0) {
        *weight_min = 1;
        *weight_cost = 1000;
    } else {
        *weight_min = 100;
        *weight_cost = 10;
    }
}

static void append_piece(char *buffer, size_t cap, const char *piece) {
    size_t used = strlen(buffer);
    if (used >= cap - 1) {
        return;
    }
    strncat(buffer, piece, cap - used - 1);
}

static void list_push(RouteList *list, const Route *item) {
    if (list->count >= list->capacity) {
        int next = list->capacity == 0 ? 16 : list->capacity * 2;
        Route *grown = (Route *)realloc(list->items, sizeof(Route) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        list->items = grown;
        list->capacity = next;
    }
    list->items[list->count] = *item;
    list->count += 1;
}

static void push_route(RouteList *list, const Leg *first, const Leg *second,
                       const char *pref) {
    Route item;
    memset(&item, 0, sizeof(item));
    item.order = list->count;
    copy_text(item.path, sizeof(item.path), first->src);
    copy_text(item.ids, sizeof(item.ids), first->id);
    item.mins = eff_mins(first);
    item.cost = first->cost;
    append_piece(item.path, sizeof(item.path), ">");
    append_piece(item.path, sizeof(item.path), first->dst);
    if (second != NULL) {
        item.mins += eff_mins(second);
        item.cost += second->cost;
        append_piece(item.path, sizeof(item.path), ">");
        append_piece(item.path, sizeof(item.path), second->dst);
        append_piece(item.ids, sizeof(item.ids), ",");
        append_piece(item.ids, sizeof(item.ids), second->id);
    }
    long long weight_min = 0;
    long long weight_cost = 0;
    weights_for(pref, &weight_min, &weight_cost);
    item.score = weight_min * item.mins + weight_cost * (item.cost / 100LL);
    list_push(list, &item);
}

static int compare_route(const void *left, const void *right) {
    const Route *a = (const Route *)left;
    const Route *b = (const Route *)right;
    if (a->score != b->score) {
        return a->score < b->score ? -1 : 1;
    }
    if (a->mins != b->mins) {
        return a->mins < b->mins ? -1 : 1;
    }
    if (a->cost != b->cost) {
        return a->cost < b->cost ? -1 : 1;
    }
    int order = strcmp(a->path, b->path);
    if (order != 0) {
        return order;
    }
    if (a->order != b->order) {
        return a->order < b->order ? -1 : 1;
    }
    return 0;
}

static const char *check_budget(const char *token, long long *value) {
    if (!parse_int(token, value)) {
        return "ERR SYNTAX";
    }
    if (*value < 0 || *value > 100000000LL) {
        return "ERR RANGE";
    }
    return NULL;
}

static void build_ranked(Store *store, const char *src, const char *dst,
                         long long budget, const char *pref, RouteList *list) {
    int total = 0;
    Leg *legs = store_all(store, &total);
    if (legs == NULL) {
        return;
    }
    for (int i = 0; i < total; i += 1) {
        const Leg *first = &legs[i];
        if (strcmp(first->src, src) != 0) {
            continue;
        }
        if (strcmp(first->dst, dst) == 0) {
            if ((long long)first->cost <= budget) {
                push_route(list, first, NULL, pref);
            }
            continue;
        }
        if (strcmp(first->dst, src) == 0) {
            continue;
        }
        for (int j = 0; j < total; j += 1) {
            const Leg *second = &legs[j];
            if (strcmp(second->id, first->id) == 0) {
                continue;
            }
            if (strcmp(second->src, first->dst) != 0) {
                continue;
            }
            if (strcmp(second->dst, dst) != 0) {
                continue;
            }
            if ((long long)first->cost + (long long)second->cost <= budget) {
                push_route(list, first, second, pref);
            }
        }
    }
    free(legs);
    if (list->count > 1) {
        qsort(list->items, (size_t)list->count, sizeof(Route), compare_route);
    }
}

void cmd_plan(Store *store, char tokens[][TOKEN_MAX], int argc) {
    if (argc != 4) {
        printf("ERR ARGS\n");
        return;
    }
    const char *src = tokens[0];
    const char *dst = tokens[1];
    if (!valid_name(src) || !valid_name(dst)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(src, dst) == 0) {
        printf("ERR RANGE\n");
        return;
    }
    long long budget = 0;
    const char *code = check_budget(tokens[2], &budget);
    if (code != NULL) {
        printf("%s\n", code);
        return;
    }
    if (!parse_pref(tokens[3])) {
        printf("ERR SYNTAX\n");
        return;
    }
    RouteList list;
    list.items = NULL;
    list.count = 0;
    list.capacity = 0;
    build_ranked(store, src, dst, budget, tokens[3], &list);
    if (list.count == 0) {
        printf("ERR NO_ROUTE\n");
        free(list.items);
        return;
    }
    const Route *best = &list.items[0];
    printf("OK %lld %lld %lld %s %s\n", best->mins, best->cost, best->score,
           best->path, best->ids);
    free(list.items);
}

void cmd_rank(Store *store, char tokens[][TOKEN_MAX], int argc) {
    if (argc != 5) {
        printf("ERR ARGS\n");
        return;
    }
    const char *src = tokens[0];
    const char *dst = tokens[1];
    if (!valid_name(src) || !valid_name(dst)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(src, dst) == 0) {
        printf("ERR RANGE\n");
        return;
    }
    long long budget = 0;
    const char *code = check_budget(tokens[2], &budget);
    if (code != NULL) {
        printf("%s\n", code);
        return;
    }
    if (!parse_pref(tokens[3])) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long k = 0;
    code = check_budget(tokens[4], &k);
    if (code != NULL) {
        printf("%s\n", code);
        return;
    }
    if (k < 1 || k > 10) {
        printf("ERR RANGE\n");
        return;
    }
    RouteList list;
    list.items = NULL;
    list.count = 0;
    list.capacity = 0;
    build_ranked(store, src, dst, budget, tokens[3], &list);
    if (list.count == 0) {
        printf("ERR NO_ROUTE\n");
        free(list.items);
        return;
    }
    int limit = (int)k;
    if (limit > list.count) {
        limit = list.count;
    }
    printf("OK %d\n", limit);
    for (int i = 0; i < limit; i += 1) {
        const Route *item = &list.items[i];
        printf("%d %lld %lld %lld %s %s\n", i + 1, item->mins, item->cost,
               item->score, item->path, item->ids);
    }
    free(list.items);
}
