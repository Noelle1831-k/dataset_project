#include "app.hpp"

namespace query {

std::string detail_line(const Kingdom &kingdom) {
    std::string text = "STATE " + kingdom.id + " " + kingdom.name + " ";
    text += kingdom.alive ? "YES" : "NO";
    text += " " + std::to_string(kingdom.gold);
    text += " " + std::to_string(kingdom.food);
    text += " " + std::to_string(kingdom.wood);
    text += " " + std::to_string(kingdom.army);
    text += " " + std::to_string(kingdom.farms);
    text += " " + std::to_string(kingdom.mines);
    text += " " + std::to_string(kingdom.mills);
    text += " " + std::to_string(kingdom.barracks);
    text += " " + std::to_string(kingdom.score());
    return text;
}

std::string state(const Store &store, const std::string &id, bool with_id) {
    if (with_id) {
        const Kingdom *kingdom = store.find(id);
        if (kingdom == nullptr) {
            return "ERR NOTFOUND";
        }
        return detail_line(*kingdom);
    }
    std::vector<std::string> ids = store.ids();
    std::string text = "LIST " + std::to_string(ids.size());
    for (const std::string &kid : ids) {
        text += " " + kid;
    }
    return text;
}

ll terrain_count(const Store &store, const std::string &terrain) {
    ll count = 0;
    for (const std::string &kid : store.ids()) {
        const Kingdom *kingdom = store.find(kid);
        if (kingdom->alive && kingdom->terrain == terrain) {
            count += 1;
        }
    }
    return count;
}

bool richest(const Store &store, const std::string &key, ll *value, std::string *id) {
    bool found = false;
    ll best = 0;
    for (const std::string &kid : store.ids()) {
        const Kingdom *kingdom = store.find(kid);
        if (!kingdom->alive) {
            continue;
        }
        ll current = 0;
        if (key == "army") {
            current = kingdom->army;
        } else if (key == "gold") {
            current = kingdom->gold;
        } else if (key == "food") {
            current = kingdom->food;
        } else {
            current = kingdom->wood;
        }
        if (!found || current > best) {
            found = true;
            best = current;
            *id = kid;
        }
    }
    *value = best;
    return found;
}

}  // namespace query
