#include "common.hpp"

using namespace std;
using namespace engine;

bool Repository::create(const string &dataset_id, const string &name) {
    if (datasets.find(dataset_id) != datasets.end() || datasets.size() >= MAX_DATASETS) {
        return false;
    }
    datasets.emplace(dataset_id, build_dataset(dataset_id, name));
    created_total += 1;
    return true;
}

Dataset *Repository::get(const string &dataset_id) {
    auto found = datasets.find(dataset_id);
    if (found == datasets.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Repository::remove(const string &dataset_id) {
    auto found = datasets.find(dataset_id);
    if (found == datasets.end()) {
        return false;
    }
    datasets.erase(found);
    removed_total += 1;
    return true;
}

size_t Repository::dataset_count() const {
    return datasets.size();
}

i64 Repository::observation_count() const {
    i64 total = 0;
    for (const auto &entry : datasets) {
        total += static_cast<i64>(entry.second.count());
    }
    return total;
}
