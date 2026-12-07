#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const User& user) {
    if (users.count(user.id) != 0) fail(Status::BadArg, "EXISTS");
    users[user.id] = user;
}

User& Registry::get(const string& uid) {
    auto found = users.find(uid);
    if (found == users.end()) fail(Status::NotFound, "NOT_FOUND");
    return found->second;
}

bool Registry::has(const string& uid) const {
    return users.find(uid) != users.end();
}

User Registry::snapshot(const string& uid) const {
    auto found = users.find(uid);
    if (found == users.end()) fail(Status::NotFound, "NOT_FOUND");
    return found->second;
}

void Registry::restore(const string& uid, const User& user) {
    users[uid] = user;
}

i64 Registry::totalSpent(const User& user) const {
    i64 total = 0;
    for (const auto& entry : user.spends) {
        total += entry.second;
    }
    return total;
}

i64 Registry::totalLimit(const User& user) const {
    i64 total = 0;
    for (const auto& entry : user.budgets) {
        total += entry.second;
    }
    return total;
}
