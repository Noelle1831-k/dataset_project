#include "app.hpp"

std::vector<std::string> stats(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (!store.active) {
        out.push_back("ERR UNINIT");
        return out;
    }
    if (!args.empty()) {
        out.push_back("ERR ARG");
        return out;
    }
    int count = static_cast<int>(store.realms.size());
    int owners[] = {0, 0, 0};
    int troops = 0;
    int gold = 0;
    int defense = 0;
    std::vector<int> troop_values;
    Realm *best = nullptr;
    int best_score = -1;
    for (int i = 0; i < count; i += 1) {
        Realm &realm = store.realms[i];
        if (realm.owner >= 0 && realm.owner < 3) {
            owners[realm.owner] += 1;
        }
        troops += realm.troops;
        gold += realm.gold;
        defense += realm.defense;
        troop_values.push_back(realm.troops);
        int current = score_of(realm);
        if (current > best_score || (current == best_score && best != nullptr && realm.rid < best->rid)) {
            best = &realm;
            best_score = current;
        }
    }
    int mean = count ? troops / count : 0;
    std::sort(troop_values.begin(), troop_values.end());
    int median = count ? troop_values[(count - 1) / 2] : 0;
    int best_id = best != nullptr ? best->rid : 0;
    int best_value = best_score > 0 ? best_score : 0;
    std::string line = "STATS " + std::to_string(store.turn) + " " + std::to_string(count);
    line += " " + std::to_string(owners[1]) + " " + std::to_string(owners[2]);
    line += " " + std::to_string(owners[0]);
    line += " " + std::to_string(troops) + " " + std::to_string(gold);
    line += " " + std::to_string(defense) + " " + std::to_string(mean);
    line += " " + std::to_string(median) + " " + std::to_string(best_id);
    line += " " + std::to_string(best_value);
    out.push_back(line);
    return out;
}
