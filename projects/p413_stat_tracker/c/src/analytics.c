#include "app.h"

Totals compute_totals(const Store *store) {
    Totals aggregate;
    int index;
    aggregate.goals = 0;
    aggregate.assists = 0;
    aggregate.saves = 0;
    aggregate.points = 0;
    for (index = 0; index < store->count; ++index) {
        aggregate.goals += store->items[index].goals;
        aggregate.assists += store->items[index].assists;
        aggregate.saves += store->items[index].saves;
    }
    aggregate.points = aggregate.goals + aggregate.assists + aggregate.saves;
    return aggregate;
}

const char *cmd_stats(Store *store, const ParsedLine *parsed) {
    Totals aggregate;
    long long avg_goals;
    long long avg_assists;
    long long avg_saves;
    long long avg_points;
    int count;
    if (parsed->argc != 0) {
        return "ERR SYNTAX";
    }
    count = store->count;
    aggregate = compute_totals(store);
    if (count == 0) {
        printf("STATS 0 0 0 0 0 0 0 0 0\n");
        return NULL;
    }
    avg_goals = aggregate.goals / count;
    avg_assists = aggregate.assists / count;
    avg_saves = aggregate.saves / count;
    avg_points = aggregate.points / count;
    printf("STATS %d %lld %lld %lld %lld %lld %lld %lld %lld\n",
           count, aggregate.goals, aggregate.assists, aggregate.saves,
           aggregate.points, avg_goals, avg_assists, avg_saves, avg_points);
    return NULL;
}
