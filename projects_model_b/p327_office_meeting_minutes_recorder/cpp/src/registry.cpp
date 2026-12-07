#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool id_less(const Record &left, const Record &right) {
    return left.id < right.id;
}

}  // namespace

Record *Registry::find(const string &record_id) {
    for (Record &record : rows_) {
        if (record.id == record_id) {
            return &record;
        }
    }
    return nullptr;
}

const Record *Registry::find(const string &record_id) const {
    for (const Record &record : rows_) {
        if (record.id == record_id) {
            return &record;
        }
    }
    return nullptr;
}

bool Registry::contains(const string &record_id) const {
    return find(record_id) != nullptr;
}

void Registry::put(const Record &record) {
    Record *existing = find(record.id);
    if (existing == nullptr) {
        rows_.push_back(record);
        ++registrations_;
    } else {
        *existing = record;
    }
}

bool Registry::erase(const string &record_id) {
    for (size_t index = 0; index < rows_.size(); ++index) {
        if (rows_[index].id == record_id) {
            rows_.erase(rows_.begin() + static_cast<long>(index));
            ++removals_;
            return true;
        }
    }
    return false;
}

size_t Registry::size() const {
    return rows_.size();
}

vector<Record> Registry::all() const {
    return rows_;
}

vector<Record> Registry::ordered() const {
    vector<Record> result = rows_;
    sort(result.begin(), result.end(), [](const Record &left, const Record &right) {
        if (left.date != right.date) {
            return left.date < right.date;
        }
        return id_less(left, right);
    });
    return result;
}
