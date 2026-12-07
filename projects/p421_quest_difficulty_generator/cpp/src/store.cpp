#include "app.hpp"

Quest::Quest() : qid(""), tier(1), enemy(1), skill(1), time(1) {
}

Quest::Quest(const std::string &id, int level, int foes, int craft, int limit)
    : qid(id), tier(level), enemy(foes), skill(craft), time(limit) {
}

Quest Quest::clone() const {
    Quest copy(qid, tier, enemy, skill, time);
    return copy;
}

Store::Store() : capacity(100) {
}

void Store::reset(int cap) {
    capacity = cap;
    quests.clear();
}

int Store::count() const {
    return static_cast<int>(quests.size());
}

bool Store::has(const std::string &qid) const {
    return quests.find(qid) != quests.end();
}

Quest *Store::get(const std::string &qid) {
    std::map<std::string, Quest>::iterator found = quests.find(qid);
    if (found == quests.end()) {
        return NULL;
    }
    return &found->second;
}

const Quest *Store::get(const std::string &qid) const {
    std::map<std::string, Quest>::const_iterator found = quests.find(qid);
    if (found == quests.end()) {
        return NULL;
    }
    return &found->second;
}

bool Store::put(const Quest &quest) {
    bool exists = quests.find(quest.qid) != quests.end();
    if (!exists && static_cast<int>(quests.size()) >= capacity) {
        return false;
    }
    quests[quest.qid] = quest;
    return true;
}

bool Store::remove(const std::string &qid) {
    std::map<std::string, Quest>::iterator found = quests.find(qid);
    if (found == quests.end()) {
        return false;
    }
    quests.erase(found);
    return true;
}

std::vector<Quest> Store::values() const {
    std::vector<Quest> result;
    std::map<std::string, Quest>::const_iterator it = quests.begin();
    while (it != quests.end()) {
        result.push_back(it->second);
        ++it;
    }
    return result;
}
