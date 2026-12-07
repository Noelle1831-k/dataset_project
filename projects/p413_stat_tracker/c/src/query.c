#include "app.h"

long long metric_value(const Player *player, const char *metric) {
    if (strcmp(metric, "goals") == 0) {
        return player->goals;
    }
    if (strcmp(metric, "assists") == 0) {
        return player->assists;
    }
    if (strcmp(metric, "saves") == 0) {
        return player->saves;
    }
    return player->goals + player->assists + player->saves;
}

void format_player(const Player *player, char *out, size_t size) {
    snprintf(out, size, "PLAYER %d %s %lld %lld %lld",
             player->id, player->name, player->goals,
             player->assists, player->saves);
}

const char *cmd_query(Store *store, const ParsedLine *parsed) {
    const char *metric;
    long long low;
    long long high;
    const char *error;
    int index;
    int found = 0;
    char line[160];
    if (parsed->argc != 3) {
        return "ERR SYNTAX";
    }
    metric = parse_metric(parsed->args[0]);
    if (metric == NULL) {
        return "ERR METRIC";
    }
    error = parse_int(parsed->args[1], 0, MAX_METRIC, &low);
    if (error != NULL) {
        return error;
    }
    error = parse_int(parsed->args[2], 0, MAX_METRIC, &high);
    if (error != NULL) {
        return error;
    }
    if (low > high) {
        return "ERR ARG";
    }
    for (index = 0; index < store->count; ++index) {
        long long value = metric_value(&store->items[index], metric);
        if (value < low || value > high) {
            continue;
        }
        format_player(&store->items[index], line, sizeof(line));
        printf("%s\n", line);
        found = 1;
    }
    if (!found) {
        printf("NONE\n");
    }
    return NULL;
}
