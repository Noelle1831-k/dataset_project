#include "common.hpp"
using namespace std;
using namespace engine;

Dataset &Registry::add(Dataset dataset) {
    if (items_.count(dataset.id) != 0) fail("ARG");
    string ident = dataset.id;
    order_.push_back(ident);
    auto result = items_.emplace(ident, std::move(dataset));
    return result.first->second;
}

Dataset &Registry::get(const string &id) {
    auto found = items_.find(id);
    if (found == items_.end()) fail("NOT_FOUND");
    return found->second;
}

vector<Dataset *> Registry::values() {
    vector<Dataset *> result;
    result.reserve(order_.size());
    for (const string &id : order_) result.push_back(&items_.at(id));
    return result;
}

size_t Registry::size() const {
    return items_.size();
}
