#include "app.hpp"

namespace analytics {

ll median(std::vector<ll> values) {
    std::sort(values.begin(), values.end());
    std::size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    ll left = values[count / 2 - 1];
    ll right = values[count / 2];
    return (left + right) / 2;
}

std::string stats(const Store &store, ll undo_depth, ll undo_total) {
    ll totals[4] = {0, 0, 0, 0};
    ll alive = 0;
    std::vector<ll> armies;
    for (const std::string &kid : store.ids()) {
        const Kingdom *kingdom = store.find(kid);
        if (!kingdom->alive) {
            continue;
        }
        alive += 1;
        totals[0] += kingdom->gold;
        totals[1] += kingdom->food;
        totals[2] += kingdom->wood;
        totals[3] += kingdom->army;
        armies.push_back(kingdom->army);
    }
    ll mean_army = alive > 0 ? totals[3] / alive : 0;
    ll median_army = median(armies);
    ll strongest_value = 0;
    std::string strongest_id = "-";
    if (query::richest(store, "army", &strongest_value, &strongest_id)) {
        // identifier already filled by richest
    }
    const Kingdom *top = ranking::leader(store);
    std::string leader_id = top == nullptr ? "-" : top->id;
    std::string head = "STATS kingdoms=" + std::to_string(store.ids().size());
    head += " alive=" + std::to_string(alive);
    head += " gold=" + std::to_string(totals[0]);
    head += " food=" + std::to_string(totals[1]);
    head += " wood=" + std::to_string(totals[2]);
    head += " army=" + std::to_string(totals[3]);
    head += " mean_army=" + std::to_string(mean_army);
    head += " median_army=" + std::to_string(median_army);
    head += " battles=" + std::to_string(store.battles);
    head += " conquests=" + std::to_string(store.conquests);
    head += " strongest=" + strongest_id;
    head += " tick=" + std::to_string(store.tick);
    head += " undo=" + std::to_string(undo_depth);
    head += " recorded=" + std::to_string(undo_total);
    head += " leader=" + leader_id;
    const char *const order[5] = {"FOREST", "HILL", "MOUNTAIN", "PLAIN", "SWAMP"};
    for (int index = 0; index < 5; index += 1) {
        head += "\nTERRAIN " + std::string(order[index]) + " " +
                std::to_string(query::terrain_count(store, order[index]));
    }
    return head;
}

}  // namespace analytics
