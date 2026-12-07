#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Session &session) {
    if (items_.find(session.sid) != items_.end()) {
        throw EngineError(Status::BadArg, "DUP_ID");
    }
    items_.emplace(session.sid, session);
}

void Registry::replace(const Session &session) {
    items_[session.sid] = session;
}

void Registry::restore(const Session &session) {
    items_[session.sid] = session;
}

const Session *Registry::find(i64 sid) const {
    auto entry = items_.find(sid);
    if (entry == items_.end()) {
        return nullptr;
    }
    return &entry->second;
}

const Session &Registry::require_session(i64 sid) const {
    const Session *session = find(sid);
    if (session == nullptr) {
        throw EngineError(Status::NotFound, "NO_ENTITY");
    }
    return *session;
}

Session &Registry::require_mutable(i64 sid) {
    auto entry = items_.find(sid);
    if (entry == items_.end()) {
        throw EngineError(Status::NotFound, "NO_ENTITY");
    }
    return entry->second;
}

void Registry::remove_session(i64 sid) {
    auto entry = items_.find(sid);
    if (entry == items_.end()) {
        throw EngineError(Status::NotFound, "NO_ENTITY");
    }
    items_.erase(entry);
}

vector<Session> Registry::all() const {
    vector<Session> sessions;
    for (const auto &entry : items_) {
        sessions.push_back(entry.second);
    }
    return sessions;
}

vector<Session> Registry::by_lang(const string &lang) const {
    vector<Session> sessions;
    for (const auto &entry : items_) {
        if (entry.second.lang == lang) {
            sessions.push_back(entry.second);
        }
    }
    return sessions;
}

size_t Registry::count() const {
    return items_.size();
}
