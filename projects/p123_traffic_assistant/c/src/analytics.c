#include "app.h"

void network_stats(State *state, char *buffer, size_t size) {
    Road *rows[MAX_ROADS];
    int count = road_collect(state, rows);
    long long total_flow = 0;
    long long total_accidents = 0;
    long long total_quality = 0;
    long long congested = 0;
    long long busiest_flow;
    const char *busiest_id;
    int index;
    if (count == 0) {
        snprintf(buffer, size, "STATS 0 0 0 0 0 -");
        return;
    }
    busiest_id = rows[0]->id;
    busiest_flow = rows[0]->flow;
    for (index = 0; index < count; index += 1) {
        Road *road = rows[index];
        total_flow += road->flow;
        total_accidents += road->accident;
        total_quality += road->quality;
        if (road->flow >= 7000) {
            congested += 1;
        }
        if (road->flow > busiest_flow) {
            busiest_flow = road->flow;
            busiest_id = road->id;
        }
    }
    snprintf(buffer, size, "STATS %d %lld %lld %lld %lld %s",
             count, total_flow, total_accidents,
             total_quality / count, congested, busiest_id);
}

void command_stats(State *state, int argc, char **args, Output *out) {
    char line[MAX_OUT_LEN];
    (void)args;
    if (argc != 0) {
        output_add(out, "ERR ARGS");
        return;
    }
    network_stats(state, line, sizeof(line));
    output_add(out, line);
}
