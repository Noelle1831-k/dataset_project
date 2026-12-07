#include "app.hpp"

static void appendStat(std::vector<std::string> &lines, const char *key,
                       long long value) {
    char buffer[128];
    std::snprintf(buffer, sizeof(buffer), "STATS %s %lld", key, value);
    lines.push_back(std::string(buffer));
}

std::vector<std::string> statsLines(const Store &store,
                                    const std::vector<const Product *> &products) {
    long long sold = 0;
    long long revenue = 0;
    for (std::size_t i = 0; i < products.size(); i += 1) {
        sold += products[i]->sold;
        revenue += products[i]->revenue;
    }
    long long cogs = cogsFor(products);
    long long gross = revenue - cogs;
    long long net = gross - store.overheadPaid - store.marketingSpent;
    std::vector<std::string> lines;
    appendStat(lines, "turns", store.turn);
    appendStat(lines, "cash", store.cash);
    appendStat(lines, "awareness", store.awareness);
    appendStat(lines, "products", static_cast<long long>(products.size()));
    appendStat(lines, "in_stock", countInStock(products));
    appendStat(lines, "stock", totalUnits(products));
    appendStat(lines, "sold", sold);
    appendStat(lines, "revenue", revenue);
    appendStat(lines, "cogs", cogs);
    appendStat(lines, "gross_profit", gross);
    appendStat(lines, "overhead", store.overheadPaid);
    appendStat(lines, "marketing", store.marketingSpent);
    appendStat(lines, "net", net);
    appendStat(lines, "inventory_value", inventoryValue(products));
    appendStat(lines, "avg_price", averagePrice(products));
    appendStat(lines, "best_sku", bestSku(products));
    return lines;
}
