#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Asset *Registry::create(const string &ident, i64 width, i64 height,
                        i64 base, i64 intensity) {
    if (store_.count(ident) != 0) {
        return nullptr;
    }
    Asset asset;
    asset.ident = ident;
    asset.width = width;
    asset.height = height;
    asset.base = base;
    asset.intensity = intensity;
    store_.emplace(ident, asset);
    order_.push_back(ident);
    return &store_.find(ident)->second;
}

Asset *Registry::find(const string &ident) {
    auto position = store_.find(ident);
    if (position == store_.end()) {
        return nullptr;
    }
    return &position->second;
}

vector<Asset> Registry::items() const {
    vector<Asset> result;
    result.reserve(order_.size());
    for (const string &ident : order_) {
        result.push_back(store_.at(ident));
    }
    return result;
}

size_t Registry::count() const {
    return order_.size();
}

i64 Registry::sample_total() const {
    i64 total = 0;
    for (const string &ident : order_) {
        total += static_cast<i64>(store_.at(ident).samples.size());
    }
    return total;
}

}  // namespace engine
