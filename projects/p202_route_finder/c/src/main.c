#include "app.h"

static void print_error(const char *error) {
    printf("ERR %s\n", error);
}

int main(void) {
    Store store;
    History history;
    char line[8192];
    store.count = 0;
    history.count = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[20];
        int amount = 0;
        char *token = strtok(line, " \t\r\n");
        while (token != NULL && amount < 20) {
            tokens[amount] = token;
            amount += 1;
            token = strtok(NULL, " \t\r\n");
        }
        if (amount == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(tokens[0], "ADD_ROAD") == 0) {
            Road road;
            const char *error = parse_add(tokens + 1, amount - 1, &road);
            if (error == NULL) {
                error = add_road(&store, &history, &road);
            }
            if (error != NULL) {
                print_error(error);
            } else {
                printf("OK ADD %s\n", road.id);
            }
        } else if (strcmp(tokens[0], "UPDATE_ROAD") == 0) {
            Road update;
            const char *error = parse_update(tokens + 1, amount - 1, &update);
            if (error == NULL) {
                error = update_road(&store, &history, &update);
            }
            if (error != NULL) {
                print_error(error);
            } else {
                printf("OK UPDATE %s\n", update.id);
            }
        } else if (strcmp(tokens[0], "DELETE_ROAD") == 0) {
            char id[MAX_ID + 1];
            const char *error = parse_delete(tokens + 1, amount - 1, id);
            if (error == NULL) {
                error = delete_road(&store, &history, id);
            }
            if (error != NULL) {
                print_error(error);
            } else {
                printf("OK DELETE %s\n", id);
            }
        } else if (strcmp(tokens[0], "ROUTE") == 0) {
            RouteArgs request;
            const char *error = parse_route(tokens + 1, amount - 1, &request);
            if (error == NULL) {
                long long cost;
                int hops;
                int path[MAX_NODE];
                int path_len;
                int index;
                if (shortest_path(&store, request.src, request.dst, &cost, &hops,
                        path, &path_len, &error)) {
                    printf("ROUTE %lld %d", cost, hops);
                    for (index = 0; index < path_len; index += 1) {
                        printf(" %d", path[index]);
                    }
                    printf("\n");
                } else {
                    print_error(error);
                }
            } else {
                print_error(error);
            }
        } else if (strcmp(tokens[0], "RANK") == 0) {
            RankArgs request;
            const char *error = parse_rank(tokens + 1, amount - 1, &request);
            if (error == NULL) {
                RankRow rows[MAX_ROADS];
                int ranked = rank_roads(&store, request.limit, request.min_quality,
                    request.max_traffic, rows);
                int index;
                printf("RANK %d\n", ranked);
                for (index = 0; index < ranked; index += 1) {
                    printf("%d %s %d %d %d %d\n", rows[index].position,
                        rows[index].road.id, rows[index].road_score,
                        rows[index].road.distance, rows[index].road.traffic,
                        rows[index].road.quality);
                }
            } else {
                print_error(error);
            }
        } else if (strcmp(tokens[0], "STATS") == 0) {
            if (amount != 1) {
                print_error("BAD_ARGS");
            } else {
                Stats stats = network_stats(&store);
                printf("STATS roads=%d nodes=%d total_distance=%lld avg_distance=%lld"
                    " min_distance=%d max_distance=%d incidents=%d components=%d\n",
                    stats.roads, stats.nodes, stats.total, stats.average,
                    stats.minimum, stats.maximum, stats.incidents, stats.components);
            }
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            char action[MAX_ID + 1];
            char id[MAX_ID + 1];
            if (amount != 1) {
                print_error("BAD_ARGS");
            } else if (!undo(&store, &history, action, id)) {
                print_error("EMPTY");
            } else {
                printf("UNDO %s %s\n", action, id);
            }
        } else {
            print_error("UNKNOWN");
        }
    }
    return 0;
}
