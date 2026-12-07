#include "app.h"

static void sort_values(int *values, int count)
{
    for (int i = 1; i < count; i++) {
        int current = values[i];
        int cursor = i - 1;
        while (cursor >= 0 && values[cursor] > current) {
            values[cursor + 1] = values[cursor];
            cursor--;
        }
        values[cursor + 1] = current;
    }
}

void stats_line(Store *store, const char *mode, char *out, int cap)
{
    Route **routes = NULL;
    int *values = NULL;
    int count = 0;
    int sum = 0;
    int mean = 0;
    int median = 0;
    int lowest = 0;
    int highest = 0;
    if (store_count(store) > 0) {
        routes = (Route **)malloc(sizeof(Route *) * (size_t)store_count(store));
        if (routes != NULL) {
            count = collect_mode(store, mode, routes, store_count(store));
        }
    }
    if (count == 0) {
        free(routes);
        snprintf(out, (size_t)cap, "STATS 0 0 0 0 0 0");
        return;
    }
    values = (int *)malloc(sizeof(int) * (size_t)count);
    if (values == NULL) {
        free(routes);
        snprintf(out, (size_t)cap, "STATS 0 0 0 0 0 0");
        return;
    }
    for (int i = 0; i < count; i++) {
        values[i] = compute_score(routes[i]);
        sum += values[i];
    }
    sort_values(values, count);
    mean = sum / count;
    median = values[(count - 1) / 2];
    lowest = values[0];
    highest = values[count - 1];
    snprintf(out, (size_t)cap, "STATS %d %d %d %d %d %d", count, sum,
             mean, median, lowest, highest);
    free(values);
    free(routes);
}
