#include "app.hpp"

Store::Store() {}

void Store::add(const Match &record) {
    if (records_.find(record.id) != records_.end()) {
        throw AppError("EXISTS");
    }
    records_[record.id] = record;
}

const Match *Store::get(const std::string &id) const {
    std::map<std::string, Match>::const_iterator found = records_.find(id);
    if (found == records_.end()) {
        return nullptr;
    }
    return &(found->second);
}

void Store::replace(const Match &record) {
    std::map<std::string, Match>::iterator found = records_.find(record.id);
    if (found == records_.end()) {
        throw AppError("NOT_FOUND");
    }
    found->second = record;
}

void Store::remove(const std::string &id) {
    std::map<std::string, Match>::iterator found = records_.find(id);
    if (found == records_.end()) {
        throw AppError("NOT_FOUND");
    }
    records_.erase(found);
}

std::vector<Match> Store::all() const {
    std::vector<Match> result;
    result.reserve(records_.size());
    for (std::map<std::string, Match>::const_iterator it = records_.begin();
         it != records_.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

std::size_t Store::size() const {
    return records_.size();
}
