#include "app.h"

void cmd_stats(struct Store *store, char **args, int argc, char *out, size_t cap) {
    (void)args;
    if (argc != 0) {
        set_output(out, cap, "ERR ARGS");
        return;
    }
    long long roads = 0;
    long long total_distance = 0;
    long long total_congestion = 0;
    int max_congestion = 0;
    long long accident_roads = 0;
    long long total_accidents = 0;
    int i = 0;
    while (i < store->count) {
        const struct Road *road = &store->roads[i];
        if (road->active) {
            roads += 1;
            total_distance += road->distance;
            total_congestion += road->congestion;
            total_accidents += road->accidents;
            if (road->congestion > max_congestion) {
                max_congestion = road->congestion;
            }
            if (road->accidents > 0) {
                accident_roads += 1;
            }
        }
        i += 1;
    }
    long long average = 0;
    if (roads > 0) {
        average = total_congestion * 10000 / roads;
    }
    append_output(out, cap, "STATS %lld %lld %lld %d %lld %lld", roads, total_distance,
                  average, max_congestion, accident_roads, total_accidents);
}
