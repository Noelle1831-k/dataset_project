#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::create_world(int count) {
    provinces.clear();
    armies.clear();
    for (int index = 1; index <= count; ++index) {
        Province province = build_province(index);
        provinces[province.pid] = province;
    }
    turn = 0;
    initialized = true;
}

Army Registry::add_army(const string &aid, const string &owner, i64 strength) {
    Army army{aid, owner, strength, "reserve"};
    armies[aid] = army;
    return army;
}

const Province *Registry::get_province(const string &pid) const {
    auto found = provinces.find(pid);
    return found == provinces.end() ? nullptr : &found->second;
}

Province *Registry::get_province(const string &pid) {
    auto found = provinces.find(pid);
    return found == provinces.end() ? nullptr : &found->second;
}

const Army *Registry::get_army(const string &aid) const {
    auto found = armies.find(aid);
    return found == armies.end() ? nullptr : &found->second;
}

Army *Registry::get_army(const string &aid) {
    auto found = armies.find(aid);
    return found == armies.end() ? nullptr : &found->second;
}

void Registry::remove_army(const string &aid) {
    armies.erase(aid);
}

vector<string> Registry::owner_names() const {
    set<string> names;
    for (const auto &entry : provinces) {
        if (entry.second.owner != "none") names.insert(entry.second.owner);
    }
    for (const auto &entry : armies) names.insert(entry.second.owner);
    return vector<string>(names.begin(), names.end());
}

tuple<i64, i64, i64> Registry::totals() const {
    i64 garrison = 0;
    for (const auto &entry : provinces) garrison += entry.second.garrison;
    return {static_cast<i64>(provinces.size()), static_cast<i64>(armies.size()), garrison};
}
