#include "app.hpp"

using namespace std;

Record::Record() : id(0), name(), score(-1), city() {
}

Record::Record(int id, const string &name, int score, const string &city)
    : id(id), name(name), score(score), city(city) {
}

Record Record::copy() const {
    return Record(id, name, score, city);
}

bool Record::missing(const string &field) const {
    if (field == "name") {
        return name == "_";
    }
    if (field == "city") {
        return city == "_";
    }
    return score < 0;
}

int Store::count() const {
    return static_cast<int>(rows.size());
}

bool Store::get(int id, Record &out) const {
    map<int, Record>::const_iterator found = rows.find(id);
    if (found == rows.end()) {
        return false;
    }
    out = found->second;
    return true;
}

bool Store::insert(const Record &record) {
    if (count() >= MAX_RECORDS || rows.find(record.id) != rows.end()) {
        return false;
    }
    rows[record.id] = record;
    return true;
}

bool Store::remove(int id, Record &out) {
    map<int, Record>::iterator found = rows.find(id);
    if (found == rows.end()) {
        return false;
    }
    out = found->second;
    rows.erase(found);
    return true;
}

bool Store::replace(const Record &record) {
    if (rows.find(record.id) == rows.end()) {
        return false;
    }
    rows[record.id] = record;
    return true;
}

vector<Record> Store::all() const {
    vector<Record> result;
    for (map<int, Record>::const_iterator it = rows.begin(); it != rows.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}
