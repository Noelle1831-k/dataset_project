#include "common.hpp"
using namespace std;
namespace engine {
const Strategy* Registry::get(const string& sid) const {
    auto found = items_.find(sid);
    return found == items_.end() ? nullptr : &found->second;
}
void Registry::put(const Strategy& item) {
    items_[item.id] = item;
}
void Registry::remove(const string& sid) {
    items_.erase(sid);
}
vector<Strategy> Registry::all() const {
    vector<Strategy> rows;
    rows.reserve(items_.size());
    for (const auto& entry : items_) rows.push_back(entry.second);
    sort(rows.begin(), rows.end(), [](const Strategy& a, const Strategy& b) {
        return a.id < b.id;
    });
    return rows;
}
size_t Registry::count() const {
    return items_.size();
}
vector<Strategy> Registry::snapshot() const {
    return all();
}
void Registry::restore(const vector<Strategy>& rows) {
    items_.clear();
    for (const Strategy& row : rows) items_[row.id] = row;
}
pair<i64, i64> Registry::totals() const {
    i64 games = 0;
    i64 wins = 0;
    for (const auto& entry : items_) {
        games += entry.second.games;
        wins += entry.second.wins;
    }
    return {games, wins};
}
}
