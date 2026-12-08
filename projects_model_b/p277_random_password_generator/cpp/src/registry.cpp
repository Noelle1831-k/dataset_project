#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::exists(const string& rid) const {
    return items_.count(rid) > 0;
}

Recipe* Registry::get(const string& rid) {
    auto found = items_.find(rid);
    if (found == items_.end()) {
        return nullptr;
    }
    return &found->second;
}

const Recipe* Registry::get(const string& rid) const {
    auto found = items_.find(rid);
    if (found == items_.end()) {
        return nullptr;
    }
    return &found->second;
}

void Registry::put(const Recipe& recipe) {
    items_[recipe.rid] = recipe;
}

void Registry::add(const Recipe& recipe) {
    if (exists(recipe.rid)) {
        fail(Status::Duplicate, "duplicate recipe");
    }
    items_[recipe.rid] = recipe;
}

bool Registry::remove(const string& rid) {
    auto found = items_.find(rid);
    if (found == items_.end()) {
        return false;
    }
    items_.erase(found);
    return true;
}

void Registry::removeAny(const string& rid) {
    items_.erase(rid);
}

vector<Recipe> Registry::allRecipes() const {
    vector<Recipe> result;
    for (const auto& pair : items_) {
        result.push_back(pair.second);
    }
    sort(result.begin(), result.end(), [](const Recipe& left, const Recipe& right) {
        return left.rid < right.rid;
    });
    return result;
}

size_t Registry::size() const {
    return items_.size();
}

int Registry::generatedCount() const {
    int total = 0;
    for (const auto& pair : items_) {
        if (pair.second.generated) {
            total += 1;
        }
    }
    return total;
}

int Registry::totalVersion() const {
    int total = 0;
    for (const auto& pair : items_) {
        total += pair.second.version;
    }
    return total;
}

int Registry::revision() const {
    return revision_;
}

void Registry::setRevision(int value) {
    revision_ = value;
}
