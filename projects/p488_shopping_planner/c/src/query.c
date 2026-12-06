#include "app.h"

int unchecked_of(int list_id, Item *out, int max_out) {
    int pos = 0;
    int count = 0;
    for (pos = 0; pos < g_item_count; ++pos) {
        if (g_items[pos].list_id != list_id || g_items[pos].done != 0) {
            continue;
        }
        if (count < max_out) {
            out[count] = g_items[pos];
            count += 1;
        }
    }
    return count;
}

int route_key_less(const Item *left, const Item *right, int current_zone) {
    int dz_left = abs(left->zone - current_zone);
    int dz_right = abs(right->zone - current_zone);
    if (dz_left != dz_right) {
        return dz_left < dz_right;
    }
    if (left->zone != right->zone) {
        return left->zone < right->zone;
    }
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    return left->id < right->id;
}

int plan_route(int list_id, int *out_ids, int max_out, long long *distance) {
    static Item pending[MAX_ITEMS];
    int count = unchecked_of(list_id, pending, MAX_ITEMS);
    int ordered = 0;
    int current = 0;
    *distance = 0;
    while (count > 0) {
        int best = 0;
        int pos = 0;
        for (pos = 1; pos < count; ++pos) {
            if (route_key_less(&pending[pos], &pending[best], current)) {
                best = pos;
            }
        }
        *distance += abs(pending[best].zone - current);
        current = pending[best].zone;
        if (ordered < max_out) {
            out_ids[ordered] = pending[best].id;
            ordered += 1;
        }
        for (pos = best; pos + 1 < count; ++pos) {
            pending[pos] = pending[pos + 1];
        }
        count -= 1;
    }
    *distance += abs(current);
    return ordered;
}

void handle_route(char tokens[][TOKEN_MAX], int count) {
    int ok = 0;
    int list_id = 0;
    int stops = 0;
    int pos = 0;
    long long distance = 0;
    int ids[MAX_ITEMS];
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    list_id = require_int(tokens[1], 1, 1000000, &ok);
    if (!ok) {
        return;
    }
    if (find_list(list_id) == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    stops = plan_route(list_id, ids, MAX_ITEMS, &distance);
    printf("ROUTE %d %d %lld", list_id, stops, distance);
    for (pos = 0; pos < stops; ++pos) {
        printf(" %d", ids[pos]);
    }
    printf("\n");
}

void handle_filter(char tokens[][TOKEN_MAX], int count) {
    static Item pool[MAX_ITEMS];
    int hits[MAX_ITEMS];
    int ok = 0;
    int list_id = 0;
    int total = 0;
    int found = 0;
    int pos = 1;
    int out = 0;
    const char *category = NULL;
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    list_id = require_int(tokens[1], 1, 1000000, &ok);
    if (!ok) {
        return;
    }
    if (find_list(list_id) == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    category = tokens[2];
    if (strcmp(category, "*") != 0 && !valid_word(category, CATEGORY_MAX)) {
        printf("ERR NAME\n");
        return;
    }
    total = unchecked_of(list_id, pool, MAX_ITEMS);
    for (pos = 0; pos < total; ++pos) {
        if (strcmp(category, "*") == 0 || strcmp(pool[pos].category, category) == 0) {
            hits[found] = pool[pos].id;
            found += 1;
        }
    }
    for (pos = 1; pos < found; ++pos) {
        int key = hits[pos];
        int scan = pos - 1;
        while (scan >= 0 && hits[scan] > key) {
            hits[scan + 1] = hits[scan];
            scan -= 1;
        }
        hits[scan + 1] = key;
    }
    printf("FILTER %d", found);
    for (out = 0; out < found; ++out) {
        printf(" %d", hits[out]);
    }
    printf("\n");
}
