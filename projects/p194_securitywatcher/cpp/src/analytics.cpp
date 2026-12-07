#include "app.hpp"

std::vector<std::string> do_health(Store &store,
                                   const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (!args.empty()) {
        out.push_back("ERR ARGS");
        return out;
    }
    Tally tally = store.counts();
    std::vector<Item *> rows = store.active();
    int total = store.size();
    int total_obs = 0;
    std::vector<std::string> keys = store.ordered_ids();
    for (std::size_t i = 0; i < keys.size(); ++i) {
        Item *item = store.find(keys[i]);
        total_obs += item->obs;
    }
    int active = static_cast<int>(rows.size());
    int avg_risk = 0;
    int max_risk = 0;
    if (active > 0) {
        int risk_sum = 0;
        for (std::size_t i = 0; i < rows.size(); ++i) {
            risk_sum += rows[i]->risk;
            if (rows[i]->risk > max_risk) {
                max_risk = rows[i]->risk;
            }
        }
        avg_risk = risk_sum / active;
    }
    int health = 100 - avg_risk - 2 * tally.quarantined_count;
    if (health < 0) {
        health = 0;
    }
    out.push_back("OK HEALTH " + std::to_string(total) + " " +
                  std::to_string(tally.open_count) + " " +
                  std::to_string(tally.quarantined_count) + " " +
                  std::to_string(tally.removed_count) + " " +
                  std::to_string(total_obs) + " " + std::to_string(avg_risk) +
                  " " + std::to_string(max_risk) + " " +
                  std::to_string(health));
    return out;
}
