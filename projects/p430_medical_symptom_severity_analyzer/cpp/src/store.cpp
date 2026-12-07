#include "app.hpp"

using namespace std;

Store::Store() {
    next_id = 1;
}

Record *Store::find_id(int record_id) {
    for (size_t index = 0; index < records.size(); index += 1) {
        if (records[index].id == record_id) {
            return &records[index];
        }
    }
    return NULL;
}

Record *Store::find_pair(const string &sym, int day) {
    for (size_t index = 0; index < records.size(); index += 1) {
        if (records[index].sym == sym && records[index].day == day) {
            return &records[index];
        }
    }
    return NULL;
}

Record Store::add(const string &sym, int day, int severity, int duration) {
    Record rec;
    rec.id = next_id;
    rec.sym = sym;
    rec.day = day;
    rec.severity = severity;
    rec.duration = duration;
    next_id += 1;
    records.push_back(rec);
    return rec;
}

bool Store::remove_id(int record_id) {
    for (size_t index = 0; index < records.size(); index += 1) {
        if (records[index].id == record_id) {
            records.erase(records.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

bool Store::replace(const Record &rec) {
    for (size_t index = 0; index < records.size(); index += 1) {
        if (records[index].id == rec.id) {
            records[index] = rec;
            return true;
        }
    }
    return false;
}

bool Store::restore(const Record &rec) {
    if (find_pair(rec.sym, rec.day) != NULL) {
        return false;
    }
    records.push_back(rec);
    if (rec.id >= next_id) {
        next_id = rec.id + 1;
    }
    return true;
}

vector<Record> Store::sorted_records() const {
    vector<Record> copy = records;
    sort(copy.begin(), copy.end(), [](const Record &left, const Record &right) {
        if (left.day != right.day) {
            return left.day < right.day;
        }
        return left.id < right.id;
    });
    return copy;
}

vector<Record> Store::matching(const string &sym) const {
    vector<Record> rows;
    for (size_t index = 0; index < records.size(); index += 1) {
        if (sym == "*" || records[index].sym == sym) {
            rows.push_back(records[index]);
        }
    }
    return rows;
}
