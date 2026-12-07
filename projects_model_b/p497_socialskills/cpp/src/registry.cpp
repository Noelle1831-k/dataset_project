#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(const Member& member) {
    if (members.find(member.id) != members.end()) return false;
    members[member.id] = member;
    return true;
}

Member* Registry::find(const string& id) {
    auto position = members.find(id);
    return position == members.end() ? nullptr : &position->second;
}

const Member* Registry::find(const string& id) const {
    auto position = members.find(id);
    return position == members.end() ? nullptr : &position->second;
}

vector<Member> Registry::values() const {
    vector<Member> result;
    for (const auto& entry : members) result.push_back(entry.second);
    return result;
}

map<string, Member> Registry::snapshot() const {
    return members;
}

void Registry::restore(const map<string, Member>& frame) {
    members = frame;
}

pair<i64, i64> Registry::totals() const {
    i64 sessions = 0;
    i64 points = 0;
    for (const auto& entry : members) {
        sessions += entry.second.sessions;
        points += scoreTotal(entry.second);
    }
    return {sessions, points};
}

size_t Registry::size() const {
    return members.size();
}
