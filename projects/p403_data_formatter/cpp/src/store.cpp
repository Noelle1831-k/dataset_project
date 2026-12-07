#include "app.hpp"

#include <algorithm>

using namespace std;

const Record *Store::find(int id) const {
    for (const Record &record : records) {
        if (record.id == id) {
            return &record;
        }
    }
    return nullptr;
}

Record *Store::find(int id) {
    for (Record &record : records) {
        if (record.id == id) {
            return &record;
        }
    }
    return nullptr;
}

void Store::add(const Record &record) {
    Record *existing = find(record.id);
    if (existing != nullptr) {
        *existing = record;
    } else {
        records.push_back(record);
    }
}

bool Store::remove(int id) {
    for (size_t index = 0; index < records.size(); ++index) {
        if (records[index].id == id) {
            records.erase(records.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

size_t Store::size() const {
    return records.size();
}

vector<Record> Store::allRecords() const {
    vector<Record> copy = records;
    sort(copy.begin(), copy.end(), [](const Record &left, const Record &right) {
        return left.id < right.id;
    });
    return copy;
}

vector<Record> Store::snapshot() const {
    return records;
}

void Store::restore(const vector<Record> &snapshot) {
    records = snapshot;
}

