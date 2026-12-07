#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

int Registry::size() const {
    return static_cast<int>(records_.size());
}

bool Registry::add(const Record& record) {
    auto inserted = records_.emplace(record.id, record);
    return inserted.second;
}

const Record* Registry::find(const string& id) const {
    auto found = records_.find(id);
    return found == records_.end() ? nullptr : &found->second;
}

void Registry::put(const Record& record) {
    records_[record.id] = record;
}

bool Registry::erase(const string& id) {
    return records_.erase(id) != 0;
}

vector<Record> Registry::values() const {
    vector<Record> result;
    result.reserve(records_.size());
    for (const auto& item : records_) {
        result.push_back(item.second);
    }
    sort(result.begin(), result.end(), [](const Record& left, const Record& right) {
        return compare_ids(left.id, right.id) < 0;
    });
    return result;
}

}  // namespace engine
