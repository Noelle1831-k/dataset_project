#include "common.hpp"

namespace engine {
using namespace std;

Store *Registry::find(const string &sid) {
    auto it = stores_.find(sid);
    return it == stores_.end() ? nullptr : &it->second;
}

string Registry::add(Store store) {
    if (stores_.count(store.sid) > 0) return "EXISTS";
    if (stores_.size() >= static_cast<size_t>(MAX_STORES)) return "CAPACITY";
    string sid = store.sid;
    stores_.emplace(sid, std::move(store));
    return "";
}

bool Registry::remove(const string &sid) {
    return stores_.erase(sid) > 0;
}

void Registry::reset() {
    stores_.clear();
}

size_t Registry::count() const {
    return stores_.size();
}

vector<Store *> Registry::ordered() {
    vector<Store *> result;
    for (auto &entry : stores_) result.push_back(&entry.second);
    sort(result.begin(), result.end(), [](const Store *left, const Store *right) {
        return left->sid < right->sid;
    });
    return result;
}

Totals Registry::totals() const {
    Totals result;
    result.count = static_cast<i64>(stores_.size());
    for (const auto &entry : stores_) {
        const Store &store = entry.second;
        result.net += dom_net_profit(store);
        result.revenue += store.revenue;
        result.units += store.units;
        result.stock += dom_stock_units(store);
    }
    return result;
}
} // namespace engine
