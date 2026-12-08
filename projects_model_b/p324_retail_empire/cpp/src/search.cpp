#include "common.hpp"

namespace engine {
using namespace std;

vector<string> srch_inventory_lines(const Store &store) {
    vector<string> names;
    for (const auto &entry : store.items) names.push_back(entry.first);
    sort(names.begin(), names.end());
    vector<string> lines;
    for (const string &name : names) {
        const Sku &item = store.items.at(name);
        lines.push_back("ITEM " + store.sid + " SKU=" + name +
                        " QTY=" + to_string(item.qty) +
                        " COST=" + to_string(item.avg_cost) +
                        " PRICE=" + to_string(item.price));
    }
    return lines;
}

vector<string> srch_region_report(Registry &reg, const string &region) {
    i64 matched = 0;
    for (Store *store : reg.ordered()) {
        if (store->region == region) matched += 1;
    }
    vector<string> lines;
    lines.push_back("FILTER REGION=" + region + " COUNT=" + to_string(matched));
    for (Store *store : reg.ordered()) {
        if (store->region == region) lines.push_back(met_store_line(*store));
    }
    lines.push_back(met_total_line(reg));
    return lines;
}

vector<string> srch_rank_report(Registry &reg, int limit) {
    vector<Store *> stores = reg.ordered();
    sort(stores.begin(), stores.end(), [](const Store *left, const Store *right) {
        i64 left_net = dom_net_profit(*left);
        i64 right_net = dom_net_profit(*right);
        if (left_net != right_net) return left_net > right_net;
        if (left->revenue != right->revenue) return left->revenue > right->revenue;
        return left->sid < right->sid;
    });
    vector<string> lines;
    int picked = min(limit, static_cast<int>(stores.size()));
    lines.push_back("LEADERBOARD COUNT=" + to_string(picked));
    for (int index = 0; index < picked; ++index) {
        const Store &store = *stores[static_cast<size_t>(index)];
        lines.push_back("RANK " + to_string(index + 1) + " ID=" + store.sid +
                        " NET=" + to_string(dom_net_profit(store)) +
                        " REVENUE=" + to_string(store.revenue));
    }
    return lines;
}

vector<string> srch_all_report(Registry &reg) {
    vector<string> lines;
    for (Store *store : reg.ordered()) lines.push_back(met_store_line(*store));
    lines.push_back(met_total_line(reg));
    return lines;
}
} // namespace engine
