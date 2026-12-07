#include "app.hpp"

Entry::Entry() : amount(0), goal(0), prio(0) {}

Entry::Entry(const std::string &id, const std::string &k, int amt,
             const std::string &c, int g, int p)
    : eid(id), kind(k), amount(amt), cat(c), goal(g), prio(p) {}

int Entry::balance() const {
    if (kind == "expense") {
        return amount - goal;
    }
    return amount;
}

Store::Store() : seq(0) {}

int Store::count() const {
    return static_cast<int>(entries.size());
}

Entry *Store::find(const std::string &eid) {
    std::map<std::string, Entry>::iterator it = entries.find(eid);
    if (it == entries.end()) {
        return NULL;
    }
    return &it->second;
}

bool Store::has(const std::string &eid) const {
    return entries.find(eid) != entries.end();
}

void Store::insert(const Entry &entry) {
    entries[entry.eid] = entry;
    seq += 1;
}

bool Store::remove_entry(const std::string &eid, Entry &out) {
    std::map<std::string, Entry>::iterator it = entries.find(eid);
    if (it == entries.end()) {
        return false;
    }
    out = it->second;
    entries.erase(it);
    seq += 1;
    return true;
}

std::vector<std::string> Store::ids_sorted() const {
    std::vector<std::string> ids;
    std::map<std::string, Entry>::const_iterator it = entries.begin();
    while (it != entries.end()) {
        ids.push_back(it->first);
        ++it;
    }
    return ids;
}

std::vector<Entry> Store::by_category(const std::string &cat) const {
    std::vector<Entry> out;
    std::map<std::string, Entry>::const_iterator it = entries.begin();
    while (it != entries.end()) {
        if (it->second.cat == cat) {
            out.push_back(it->second);
        }
        ++it;
    }
    return out;
}

std::vector<Entry> Store::expenses() const {
    std::vector<Entry> out;
    std::map<std::string, Entry>::const_iterator it = entries.begin();
    while (it != entries.end()) {
        if (it->second.kind == "expense") {
            out.push_back(it->second);
        }
        ++it;
    }
    return out;
}

std::vector<Entry> Store::incomes() const {
    std::vector<Entry> out;
    std::map<std::string, Entry>::const_iterator it = entries.begin();
    while (it != entries.end()) {
        if (it->second.kind == "income") {
            out.push_back(it->second);
        }
        ++it;
    }
    return out;
}

void Store::push_history(const Record &rec) {
    history.push_back(rec);
    while (static_cast<int>(history.size()) > MAX_HISTORY) {
        history.erase(history.begin());
    }
}

bool Store::pop_history(Record &out) {
    if (history.empty()) {
        return false;
    }
    out = history.back();
    history.pop_back();
    return true;
}
