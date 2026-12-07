#include "app.hpp"

Quest::Quest() {
    enemy = 0;
    skills = 0;
    timeLimit = 0;
    revision = 0;
    deleted = false;
}

Quest::Quest(const std::string &id, long long e, long long s, long long t) {
    qid = id;
    enemy = e;
    skills = s;
    timeLimit = t;
    revision = 0;
    deleted = false;
}

Snapshot Quest::snapshot() const {
    Snapshot snap;
    snap.enemy = enemy;
    snap.skills = skills;
    snap.timeLimit = timeLimit;
    snap.revision = revision;
    return snap;
}

void Quest::restore(const Snapshot &snap) {
    enemy = snap.enemy;
    skills = snap.skills;
    timeLimit = snap.timeLimit;
    revision = snap.revision;
    deleted = false;
}

Store::Store() {
    totalCreated = 0;
}

void Store::reset() {
    items.clear();
    totalCreated = 0;
}

void Store::add(const Quest &quest) {
    items[quest.qid] = quest;
    totalCreated += 1;
}

Quest *Store::find(const std::string &qid) {
    std::map<std::string, Quest>::iterator it = items.find(qid);
    if (it == items.end()) {
        return nullptr;
    }
    return &it->second;
}

Quest *Store::findActive(const std::string &qid) {
    Quest *quest = find(qid);
    if (quest == nullptr || quest->deleted) {
        return nullptr;
    }
    return quest;
}

std::vector<Quest> Store::active() {
    std::vector<Quest> result;
    for (std::map<std::string, Quest>::iterator it = items.begin(); it != items.end(); ++it) {
        if (!it->second.deleted) {
            result.push_back(it->second);
        }
    }
    return result;
}

bool Store::markDeleted(const std::string &qid, bool flag) {
    Quest *quest = find(qid);
    if (quest == nullptr) {
        return false;
    }
    quest->deleted = flag;
    return true;
}

bool Store::drop(const std::string &qid) {
    return items.erase(qid) > 0;
}

std::size_t Store::size() const {
    return items.size();
}
