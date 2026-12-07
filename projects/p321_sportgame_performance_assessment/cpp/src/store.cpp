#include "app.hpp"

Store::Store() {
    this->reset("", 0);
}

void Store::reset(const std::string &game, int slots) {
    this->sport = game;
    this->capacity = slots;
    this->initialized = !game.empty();
    this->athletes.clear();
    this->records.clear();
    this->order.clear();
    this->history.clear();
}

Athlete *Store::findAthlete(const std::string &athId) {
    std::map<std::string, Athlete>::iterator it = this->athletes.find(athId);
    if (it == this->athletes.end()) {
        return NULL;
    }
    return &it->second;
}

PerformanceRecord *Store::findRecord(int rid) {
    std::map<int, PerformanceRecord>::iterator it = this->records.find(rid);
    if (it == this->records.end()) {
        return NULL;
    }
    return &it->second;
}

int Store::rosterSize() const {
    return static_cast<int>(this->athletes.size());
}

int Store::recordSize() const {
    return static_cast<int>(this->records.size());
}

void Store::attachRecord(const PerformanceRecord &rec) {
    this->records[rec.rid] = rec;
    this->order.push_back(rec.rid);
}

void Store::detachRecord(int rid) {
    std::map<int, PerformanceRecord>::iterator it = this->records.find(rid);
    if (it != this->records.end()) {
        this->records.erase(it);
    }
    for (std::size_t idx = 0; idx < this->order.size(); ++idx) {
        if (this->order[idx] == rid) {
            this->order.erase(this->order.begin() + static_cast<long>(idx));
            break;
        }
    }
}

std::vector<PerformanceRecord> Store::athleteRecords(const std::string &athId) const {
    std::vector<PerformanceRecord> picked;
    for (std::size_t idx = 0; idx < this->order.size(); ++idx) {
        std::map<int, PerformanceRecord>::const_iterator it = this->records.find(this->order[idx]);
        if (it == this->records.end()) {
            continue;
        }
        if (it->second.athId == athId) {
            picked.push_back(it->second);
        }
    }
    return picked;
}

std::vector<Athlete> Store::athletesOfSport(const std::string &game) const {
    std::vector<Athlete> picked;
    std::map<std::string, Athlete>::const_iterator it = this->athletes.begin();
    while (it != this->athletes.end()) {
        if (it->second.sport == game) {
            picked.push_back(it->second);
        }
        ++it;
    }
    return picked;
}
