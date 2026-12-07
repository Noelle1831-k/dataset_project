#include "common.hpp"
#include <algorithm>

using namespace std;

namespace engine {

bool Registry::contains(const string& id) const {
    return items_.find(id) != items_.end();
}

bool Registry::create(const Image& image) {
    if (contains(image.id)) {
        return false;
    }
    items_.emplace(image.id, image);
    return true;
}

const Image* Registry::get(const string& id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

Image* Registry::getMutable(const string& id) {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

void Registry::replace(const Image& image) {
    items_[image.id] = image;
}

vector<Image> Registry::allItems() const {
    vector<Image> result;
    result.reserve(items_.size());
    for (const auto& entry : items_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), [](const Image& left, const Image& right) {
        return left.id < right.id;
    });
    return result;
}

vector<Image> Registry::activeItems() const {
    vector<Image> result;
    for (const Image& image : allItems()) {
        if (image.active) {
            result.push_back(image);
        }
    }
    return result;
}

i64 Registry::totalCount() const {
    return static_cast<i64>(items_.size());
}

i64 Registry::activeCount() const {
    i64 count = 0;
    for (const auto& entry : items_) {
        if (entry.second.active) {
            count += 1;
        }
    }
    return count;
}

i64 Registry::removedCount() const {
    return totalCount() - activeCount();
}

map<string, i64> Registry::filterCounts() const {
    map<string, i64> counts;
    for (const auto& entry : items_) {
        counts[entry.second.filterName] += 1;
    }
    return counts;
}

}  // namespace engine
