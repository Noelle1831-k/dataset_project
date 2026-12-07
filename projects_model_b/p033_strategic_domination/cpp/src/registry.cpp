#include "common.hpp"
using namespace std;
namespace engine {
Territory *Registry::get(const string &tid) {
    auto found = index_.find(tid);
    return found == index_.end() ? nullptr : &items_[found->second];
}
const Territory *Registry::get(const string &tid) const {
    auto found = index_.find(tid);
    return found == index_.end() ? nullptr : &items_[found->second];
}
bool Registry::has(const string &tid) const { return index_.count(tid) != 0; }
bool Registry::add(const Territory &item) {
    if (items_.size() >= static_cast<size_t>(kMaxTerritories)) return false;
    index_[item.tid] = items_.size();
    items_.push_back(item);
    return true;
}
bool Registry::remove(const string &tid) {
    auto found = index_.find(tid);
    if (found == index_.end()) return false;
    items_.erase(items_.begin() + static_cast<long>(found->second));
    index_.clear();
    for (size_t i = 0; i < items_.size(); ++i) index_[items_[i].tid] = i;
    return true;
}
void Registry::clear() { items_.clear(); index_.clear(); }
vector<Territory> Registry::snapshot() const { return items_; }
} // namespace engine
