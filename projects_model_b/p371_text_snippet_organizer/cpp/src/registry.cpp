#include "common.hpp"

using namespace std;
using namespace engine;

i64 Registry::next_seq() {
    last_seq_ += 1;
    return last_seq_;
}

bool Registry::exists(const string &id) const {
    return items_.find(id) != items_.end();
}

const Snippet &Registry::get(const string &id) const {
    auto found = items_.find(id);
    if (found == items_.end()) {
        throw CommandError(Status::NotFound);
    }
    return found->second;
}

void Registry::add(const Snippet &item) {
    if (items_.find(item.id) != items_.end()) {
        throw CommandError(Status::Exists);
    }
    if (static_cast<int>(items_.size()) >= MAX_RECORDS) {
        throw CommandError(Status::Full);
    }
    items_.emplace(item.id, item);
}

void Registry::replace(const Snippet &item) {
    if (items_.find(item.id) == items_.end()) {
        throw CommandError(Status::NotFound);
    }
    items_[item.id] = item;
}

Snippet Registry::remove(const string &id) {
    auto found = items_.find(id);
    if (found == items_.end()) {
        throw CommandError(Status::NotFound);
    }
    Snippet old = found->second;
    items_.erase(found);
    return old;
}

void Registry::restore(const Snippet &item) {
    if (static_cast<int>(items_.size()) >= MAX_RECORDS &&
        items_.find(item.id) == items_.end()) {
        throw CommandError(Status::Full);
    }
    items_[item.id] = item;
}

vector<Snippet> Registry::all_items() const {
    vector<Snippet> values;
    values.reserve(items_.size());
    for (const auto &entry : items_) {
        values.push_back(entry.second);
    }
    sort(values.begin(), values.end(), [](const Snippet &left, const Snippet &right) {
        return left.seq < right.seq;
    });
    return values;
}

size_t Registry::counts() const {
    return items_.size();
}
