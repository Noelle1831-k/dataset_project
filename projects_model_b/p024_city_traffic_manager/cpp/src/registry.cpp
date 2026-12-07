#include "common.hpp"

using namespace std;

namespace engine {
namespace reg {

Registry::Registry() = default;

void Registry::configure(i64 capacity, Mode mode) {
    if (capacity < 1 || capacity > 1000) throw EngineError("ARG");
    assets_.clear();
    capacity_ = capacity;
    mode_ = mode;
    tick_ = 0;
}

Asset *Registry::find(const string &ident) {
    auto it = assets_.find(ident);
    return it == assets_.end() ? nullptr : &it->second;
}

const Asset *Registry::find(const string &ident) const {
    auto it = assets_.find(ident);
    return it == assets_.end() ? nullptr : &it->second;
}

void Registry::insert(const Asset &asset) {
    assets_[asset.ident] = asset;
}

bool Registry::remove(const string &ident, Asset *prior) {
    auto it = assets_.find(ident);
    if (it == assets_.end()) return false;
    if (prior != nullptr) *prior = it->second;
    assets_.erase(it);
    return true;
}

i64 Registry::count() const {
    return static_cast<i64>(assets_.size());
}

vector<Asset> Registry::sortedAssets() const {
    vector<Asset> values;
    for (const auto &item : assets_) values.push_back(item.second);
    sort(values.begin(), values.end(), [](const Asset &left, const Asset &right) {
        return left.ident < right.ident;
    });
    return values;
}

pair<i64, i64> Registry::totals() const {
    i64 flow = 0;
    i64 capacity = 0;
    for (const auto &item : assets_) {
        flow += item.second.flow;
        capacity += item.second.capacity;
    }
    return {flow, capacity};
}

i64 Registry::capacity() const { return capacity_; }
Mode Registry::mode() const { return mode_; }
i64 Registry::tick() const { return tick_; }
void Registry::bump() { tick_ += 1; }
void Registry::rewind(i64 amount) { tick_ = max<i64>(0, tick_ - amount); }

}  // namespace reg
}  // namespace engine
