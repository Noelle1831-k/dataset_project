#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::addAthlete(const Athlete &athlete) {
    athletes_[athlete.athlete] = athlete;
}

const Athlete *Registry::getAthlete(const string &athleteId) const {
    auto found = athletes_.find(athleteId);
    return found == athletes_.end() ? nullptr : &found->second;
}

i64 Registry::nextRecordId() {
    i64 rec = nextRec_;
    ++nextRec_;
    return rec;
}

void Registry::addRecord(const Record &record) {
    records_[record.rec] = record;
}

const Record *Registry::getRecord(i64 recId) const {
    auto found = records_.find(recId);
    return found == records_.end() ? nullptr : &found->second;
}

bool Registry::setRecordField(i64 recId, const string &field, i64 value) {
    auto found = records_.find(recId);
    if (found == records_.end()) {
        return false;
    }
    if (field == "goals") {
        found->second.goals = value;
    } else if (field == "assists") {
        found->second.assists = value;
    } else if (field == "minutes") {
        found->second.minutes = value;
    } else if (field == "rating") {
        found->second.rating = value;
    } else {
        return false;
    }
    return true;
}

bool Registry::removeRecord(i64 recId) {
    return records_.erase(recId) > 0;
}

bool Registry::matchExists(const string &athleteId, const string &match) const {
    for (const auto &entry : records_) {
        if (entry.second.athlete == athleteId && entry.second.match == match) {
            return true;
        }
    }
    return false;
}

vector<Record> Registry::recordsFor(const string &athleteId) const {
    vector<Record> rows;
    for (const auto &entry : records_) {
        if (entry.second.athlete == athleteId) {
            rows.push_back(entry.second);
        }
    }
    return rows;
}

Aggregate Registry::aggregate(const string &athleteId) const {
    Aggregate total;
    for (const auto &entry : records_) {
        const Record &record = entry.second;
        if (record.athlete != athleteId) {
            continue;
        }
        ++total.games;
        total.goals += record.goals;
        total.assists += record.assists;
        total.minutes += record.minutes;
        total.ratingSum += record.rating;
        total.score += record.goals * 100 + record.assists * 60 +
                       record.minutes + record.rating * 10;
    }
    if (total.games > 0) {
        total.rating = total.ratingSum / total.games;
    }
    return total;
}

void Registry::restore(const Registry &snapshot) {
    athletes_ = snapshot.athletes_;
    records_ = snapshot.records_;
    nextRec_ = snapshot.nextRec_;
}

size_t Registry::athleteCount() const {
    return athletes_.size();
}

size_t Registry::recordCount() const {
    return records_.size();
}

vector<Record> Registry::allRecords() const {
    vector<Record> rows;
    for (const auto &entry : records_) {
        rows.push_back(entry.second);
    }
    return rows;
}

vector<Athlete> Registry::allAthletes() const {
    vector<Athlete> rows;
    for (const auto &entry : athletes_) {
        rows.push_back(entry.second);
    }
    return rows;
}
