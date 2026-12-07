#include "app.h"

static void copy_field(char *target, size_t size, const char *source) {
    size_t index = 0;
    while (index + 1 < size && source[index] != '\0') {
        target[index] = source[index];
        index += 1;
    }
    target[index] = '\0';
}

AggregateStats aggregate(const Store *store, const char *category) {
    AggregateStats stats;
    size_t count = 0;
    Product *items = order_products(store, category, &count);
    stats.count = count;
    stats.revenue = 0;
    stats.cost = 0;
    for (size_t index = 0; index < count; index += 1) {
        stats.revenue += items[index].revenue;
        stats.cost += items[index].cost;
    }
    stats.profit = stats.revenue - stats.cost;
    stats.margin = margin_bp(stats.revenue, stats.cost);
    stats.avg_revenue = trunc_div(stats.revenue, (long long)count);
    stats.avg_cost = trunc_div(stats.cost, (long long)count);
    stats.avg_profit = trunc_div(stats.profit, (long long)count);
    if (count == 0) {
        copy_field(stats.best, sizeof(stats.best), "-");
        copy_field(stats.worst, sizeof(stats.worst), "-");
    } else {
        copy_field(stats.best, sizeof(stats.best), items[0].pid);
        copy_field(stats.worst, sizeof(stats.worst), items[count - 1].pid);
    }
    free(items);
    return stats;
}

void report_lines(const Store *store, const char *category, FILE *out) {
    AggregateStats stats = aggregate(store, category);
    fprintf(out, "OK REPORT %zu %lld %lld %lld %lld\n", stats.count, stats.revenue,
            stats.cost, stats.profit, stats.margin);
    fprintf(out, "STATS avg_revenue=%lld avg_cost=%lld avg_profit=%lld best=%s worst=%s\n",
            stats.avg_revenue, stats.avg_cost, stats.avg_profit, stats.best, stats.worst);
}
