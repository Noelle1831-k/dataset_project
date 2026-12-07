#include "app.h"

void print_road(const Road *road) {
    printf("ROAD %s %s %s %lld %lld %lld %lld %lld %lld\n",
           road->id, road->src, road->dst, road->cap, road->demand,
           road->cost, road->queue, road->flow, road->moved);
}

int collect_matching(const City *city, const char *node, ll min_queue,
                     const Road **out) {
    int count = 0;
    int index = 0;
    while (index < city->nroads) {
        const Road *road = &city->roads[index];
        bool keep = true;
        if (node != NULL && strcmp(road->src, node) != 0) {
            keep = false;
        }
        if (road->queue < min_queue) {
            keep = false;
        }
        if (keep) {
            out[count] = road;
            count += 1;
        }
        index += 1;
    }
    return count;
}

ll congestion_bp(const Road *road) {
    return floor_div(road->queue * 10000, road->cap);
}

const char *cmd_query(City *city, char **tokens, int ntok) {
    if (ntok != 2) {
        return "ARG";
    }
    if (!is_name(tokens[1])) {
        return "ARG";
    }
    Road *road = find_road(city, tokens[1]);
    if (road == NULL) {
        return "NOENT";
    }
    print_road(road);
    return NULL;
}
