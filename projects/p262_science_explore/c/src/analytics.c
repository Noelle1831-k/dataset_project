#include "app.h"

void cmd_stats(Store *store, int argc, char **argv, char *out, size_t cap) {
    (void)argv;
    if (argc != 0) {
        out_append(out, cap, "ERR ARG");
        return;
    }
    int count = store->item_count;
    int total_runs = 0;
    int quality_sum = 0;
    Item *leader = NULL;
    for (int i = 0; i < count; ++i) {
        Item *item = &store->items[i];
        total_runs += item->runs;
        quality_sum += item->quality;
        if (leader == NULL) {
            leader = item;
            continue;
        }
        if (item->quality > leader->quality) {
            leader = item;
        } else if (item->quality == leader->quality &&
                   item->cost < leader->cost) {
            leader = item;
        } else if (item->quality == leader->quality &&
                   item->cost == leader->cost &&
                   strcmp(item->id, leader->id) < 0) {
            leader = item;
        }
    }
    int mean = count > 0 ? quality_sum / count : 0;
    const char *top = leader == NULL ? "-" : leader->id;
    out_append(out, cap, "STATS count=%d runs=%d quality_sum=%d avg_quality=%d top=%s",
               count, total_runs, quality_sum, mean, top);
}
