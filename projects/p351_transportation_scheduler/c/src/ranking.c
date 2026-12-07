#include "app.h"

long long ranking_score(const Route *route, int effective) {
    long long value = (long long)effective * 1000 + route->cost;
    return value;
}

static int compare_ranked(const void *left, const void *right) {
    const Route *a = *(const Route *const *)left;
    const Route *b = *(const Route *const *)right;
    long long left_score = ranking_score(a, effective_time(a));
    long long right_score = ranking_score(b, effective_time(b));
    if (left_score < right_score) {
        return -1;
    }
    if (left_score > right_score) {
        return 1;
    }
    int left_mode = mode_rank(a->mode);
    int right_mode = mode_rank(b->mode);
    if (left_mode != right_mode) {
        return left_mode - right_mode;
    }
    return strcmp(a->id, b->id);
}

int ranking_top(Store *store, const char *origin, const char *destination, int max_cost, int limit, Route **out, int cap) {
    int found = query_select(store, origin, destination, max_cost, out, cap);
    qsort(out, (size_t)found, sizeof(Route *), compare_ranked);
    if (found > limit) {
        found = limit;
    }
    return found;
}

void ranking_option(int position, const Route *route, char *buffer, size_t size) {
    int effective = effective_time(route);
    long long value = ranking_score(route, effective);
    snprintf(buffer, size, "OPTION %d %s %s %d %d %lld", position, route->id, route->mode, effective, route->cost,
             value);
}
