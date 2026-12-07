#include "app.hpp"

using namespace std;

Territory::Territory()
    : quota(0), rep("UNASSIGNED"), revenue(0), customers(0) {
}

Territory::Territory(const string &ident, const string &region_name,
                     const string &segment_name, const string &product_name,
                     long long quota_value)
    : id(ident), region(region_name), segment(segment_name), product(product_name),
      quota(quota_value), rep("UNASSIGNED"), revenue(0), customers(0) {
}

long long Territory::attainment() const {
    if (quota == 0) {
        return 0;
    }
    return (revenue * 10000LL) / quota;
}

bool Territory::isAssigned() const {
    return rep != "UNASSIGNED";
}

void Territory::touch(long long revenue_delta, long long customer_delta) {
    revenue += revenue_delta;
    customers += customer_delta;
}

int Store::size() const {
    return static_cast<int>(items.size());
}

Territory *Store::get(const string &ident) {
    map<string, Territory>::iterator found = items.find(ident);
    if (found == items.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Store::has(const string &ident) const {
    return items.find(ident) != items.end();
}

bool Store::insert(const Territory &territory) {
    if (static_cast<int>(items.size()) >= MAX_TERRITORIES) {
        return false;
    }
    if (items.find(territory.id) != items.end()) {
        return false;
    }
    items.insert(make_pair(territory.id, territory));
    return true;
}

bool Store::erase(const string &ident) {
    map<string, Territory>::iterator found = items.find(ident);
    if (found == items.end()) {
        return false;
    }
    items.erase(found);
    return true;
}

vector<Territory *> Store::values() {
    vector<Territory *> result;
    for (map<string, Territory>::iterator it = items.begin(); it != items.end(); ++it) {
        result.push_back(&it->second);
    }
    return result;
}
