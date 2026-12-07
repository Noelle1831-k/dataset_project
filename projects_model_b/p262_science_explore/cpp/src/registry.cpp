#include "common.hpp"

namespace engine {

Status Registry::add(const Session& session) {
    if (find(session.sid) != nullptr) {
        return Status::Duplicate;
    }
    items_.push_back(session);
    return Status::Ok;
}

const Session* Registry::find(const std::string& sid) const {
    for (const Session& session : items_) {
        if (session.sid == sid) {
            return &session;
        }
    }
    return nullptr;
}

Session* Registry::findMutable(const std::string& sid) {
    for (Session& session : items_) {
        if (session.sid == sid) {
            return &session;
        }
    }
    return nullptr;
}

Status Registry::remove(const std::string& sid) {
    for (std::size_t index = 0; index < items_.size(); ++index) {
        if (items_[index].sid == sid) {
            items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index));
            return Status::Ok;
        }
    }
    return Status::NotFound;
}

std::vector<Session> Registry::sessions() const {
    return items_;
}

std::size_t Registry::sessionCount() const {
    return items_.size();
}

i64 Registry::totalTrials() const {
    i64 total = 0;
    for (const Session& session : items_) {
        total += static_cast<i64>(session.trials.size());
    }
    return total;
}

i64 Registry::totalOutliers() const {
    i64 total = 0;
    for (const Session& session : items_) {
        total += DomainRules::outliersOf(session);
    }
    return total;
}

std::map<std::string, i64> Registry::countsByDomain() const {
    std::map<std::string, i64> counts = {{"physics", 0}, {"chemistry", 0}, {"biology", 0}};
    for (const Session& session : items_) {
        auto row = counts.find(session.domain);
        if (row != counts.end()) {
            row->second += 1;
        }
    }
    return counts;
}

std::vector<Session> Registry::snapshot() const {
    return items_;
}

void Registry::restore(const std::vector<Session>& frozen) {
    items_ = frozen;
}

}  // namespace engine
