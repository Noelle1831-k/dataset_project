#include "app.hpp"

#include <algorithm>

Session::Session() : minutes(0), priority(0), logged(0) {}

Session::Session(const std::string &id, const std::string &name, int target, int weight, int done)
    : sid(id), skill(name), minutes(target), priority(weight), logged(done) {}

HistoryRecord::HistoryRecord()
    : delta(0), minutes(0), priority(0), hasSession(false) {}

Command::Command() : minutes(0), priority(0), value(0) {}

MutationResult::MutationResult() : hasRecord(false) {}

bool Store::has(const std::string &sid) const {
    return sessions.find(sid) != sessions.end();
}

Session *Store::get(const std::string &sid) {
    std::map<std::string, Session>::iterator it = sessions.find(sid);
    if (it == sessions.end()) {
        return nullptr;
    }
    return &it->second;
}

void Store::put(const Session &session) {
    sessions[session.sid] = session;
}

void Store::drop(const std::string &sid) {
    sessions.erase(sid);
}

int Store::count() const {
    return static_cast<int>(sessions.size());
}

std::vector<Session> Store::ordered() const {
    std::vector<Session> found;
    std::map<std::string, Session>::const_iterator it = sessions.begin();
    while (it != sessions.end()) {
        found.push_back(it->second);
        ++it;
    }
    return found;
}

std::vector<Session> Store::forSkill(const std::string &skill) const {
    std::vector<Session> found;
    std::vector<Session> all = ordered();
    for (std::size_t i = 0; i < all.size(); ++i) {
        if (all[i].skill == skill) {
            found.push_back(all[i]);
        }
    }
    return found;
}

int Store::targetTotal() const {
    int total = 0;
    std::map<std::string, Session>::const_iterator it = sessions.begin();
    while (it != sessions.end()) {
        total += it->second.minutes;
        ++it;
    }
    return total;
}

int Store::loggedTotal() const {
    int total = 0;
    std::map<std::string, Session>::const_iterator it = sessions.begin();
    while (it != sessions.end()) {
        total += it->second.logged;
        ++it;
    }
    return total;
}

int Store::priorityTotal() const {
    int total = 0;
    std::map<std::string, Session>::const_iterator it = sessions.begin();
    while (it != sessions.end()) {
        total += it->second.priority;
        ++it;
    }
    return total;
}

std::vector<int> Store::minutesHistogram() const {
    std::vector<int> values;
    std::map<std::string, Session>::const_iterator it = sessions.begin();
    while (it != sessions.end()) {
        values.push_back(it->second.minutes);
        ++it;
    }
    std::sort(values.begin(), values.end());
    return values;
}
