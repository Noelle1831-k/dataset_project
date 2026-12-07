#include "app.h"

void stats_lines(const Store *store, const Product **products, int count,
                 char *buf, size_t size, size_t *used) {
    long long sold = 0;
    long long revenue = 0;
    long long cogs = 0;
    long long gross = 0;
    long long net = 0;
    int index = 0;
    for (index = 0; index < count; index += 1) {
        sold += products[index]->sold;
        revenue += products[index]->revenue;
    }
    cogs = cogs_for(products, count);
    gross = revenue - cogs;
    net = gross - store->overhead_paid - store->marketing_spent;
    emit_line(buf, size, used, "STATS turns %d", store->turn);
    emit_line(buf, size, used, "STATS cash %lld", store->cash);
    emit_line(buf, size, used, "STATS awareness %d", store->awareness);
    emit_line(buf, size, used, "STATS products %d", count);
    emit_line(buf, size, used, "STATS in_stock %d", count_in_stock(products, count));
    emit_line(buf, size, used, "STATS stock %lld", total_units(products, count));
    emit_line(buf, size, used, "STATS sold %lld", sold);
    emit_line(buf, size, used, "STATS revenue %lld", revenue);
    emit_line(buf, size, used, "STATS cogs %lld", cogs);
    emit_line(buf, size, used, "STATS gross_profit %lld", gross);
    emit_line(buf, size, used, "STATS overhead %lld", store->overhead_paid);
    emit_line(buf, size, used, "STATS marketing %lld", store->marketing_spent);
    emit_line(buf, size, used, "STATS net %lld", net);
    emit_line(buf, size, used, "STATS inventory_value %lld",
              inventory_value(products, count));
    emit_line(buf, size, used, "STATS avg_price %lld", average_price(products, count));
    emit_line(buf, size, used, "STATS best_sku %d", best_sku(products, count));
}
