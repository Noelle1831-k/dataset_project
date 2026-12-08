#include "common.hpp"

namespace engine {

using namespace std;

size_t Registry::size() const {
    return items.size();
}

const Member *Registry::find(const string &ident) const {
    map<string, Member>::const_iterator it = items.find(ident);
    if (it == items.end()) {
        return nullptr;
    }
    return &it->second;
}

Status Registry::add(const Member &member) {
    if (items.size() >= static_cast<size_t>(32)) {
        return Status::TooMany;
    }
    if (items.find(member.ident) != items.end()) {
        return Status::Duplicate;
    }
    items[member.ident] = member;
    registered += 1;
    return Status::Ok;
}

void Registry::replace(const Member &member) {
    items[member.ident] = member;
}

bool Registry::remove(const string &ident, Member &out) {
    map<string, Member>::iterator it = items.find(ident);
    if (it == items.end()) {
        return false;
    }
    out = it->second;
    items.erase(it);
    removed += 1;
    return true;
}

void Registry::restore(const Member &member) {
    items[member.ident] = member;
}

void Registry::discard(const string &ident) {
    items.erase(ident);
}

vector<string> Registry::ids() const {
    // std::map iteration is already lexicographic on the id key.
    vector<string> result;
    for (const auto &entry : items) {
        result.push_back(entry.first);
    }
    return result;
}

vector<Member> Registry::members() const {
    vector<Member> result;
    for (const auto &entry : items) {
        result.push_back(entry.second);
    }
    return result;
}

void Registry::column_sums(i64 &atk, i64 &def, i64 &sup) const {
    atk = 0;
    def = 0;
    sup = 0;
    for (const auto &entry : items) {
        atk += entry.second.atk;
        def += entry.second.def;
        sup += entry.second.sup;
    }
}

}  // namespace engine
