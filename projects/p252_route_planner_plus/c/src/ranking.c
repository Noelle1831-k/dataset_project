#include "app.h"

int compute_score(const Route *route)
{
    int effective = route->minutes + (route->minutes * route->traffic) / 200;
    int score = effective * 100;
    score += route->dist / 20;
    score += route->cost / 2;
    score += mode_code(route->mode);
    return score;
}

int route_less(const Route *a, const Route *b)
{
    int score_a = compute_score(a);
    int score_b = compute_score(b);
    if (score_a != score_b) {
        return score_a < score_b;
    }
    return strcmp(a->id, b->id) < 0;
}

void sort_routes(Route **items, int count)
{
    for (int i = 1; i < count; i++) {
        Route *current = items[i];
        int cursor = i - 1;
        while (cursor >= 0 && route_less(current, items[cursor])) {
            items[cursor + 1] = items[cursor];
            cursor--;
        }
        items[cursor + 1] = current;
    }
}

int collect_mode(Store *store, const char *mode, Route **out, int cap)
{
    Route **all = NULL;
    int total = store_count(store);
    int used = 0;
    if (total == 0) {
        return 0;
    }
    all = (Route **)malloc(sizeof(Route *) * (size_t)total);
    if (all == NULL) {
        return 0;
    }
    total = store_sorted(store, all, total);
    for (int i = 0; i < total && used < cap; i++) {
        int all_modes = mode[0] == '*' && mode[1] == '\0';
        if (all_modes || strcmp(all[i]->mode, mode) == 0) {
            out[used] = all[i];
            used++;
        }
    }
    free(all);
    return used;
}

int top_routes(Store *store, const char *mode, int limit, Route **out,
               int cap)
{
    int used = collect_mode(store, mode, out, cap);
    sort_routes(out, used);
    if (limit < used) {
        return limit;
    }
    return used;
}
