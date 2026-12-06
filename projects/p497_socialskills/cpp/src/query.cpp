#include "app.hpp"

vector<User> sorted_users(const Store &store) {
    vector<User> view;
    for (map<string, User>::const_iterator it = store.users.begin(); it != store.users.end(); ++it) {
        view.push_back(it->second);
    }
    return view;
}

vector<User> filter_min(const Store &store, int skill, int minimum) {
    vector<User> hits;
    for (map<string, User>::const_iterator it = store.users.begin(); it != store.users.end(); ++it) {
        if (it->second.scores[skill] >= minimum) {
            hits.push_back(it->second);
        }
    }
    return hits;
}

int count_at_least(const Store &store, int skill, int minimum) {
    int total = 0;
    for (map<string, User>::const_iterator it = store.users.begin(); it != store.users.end(); ++it) {
        if (it->second.scores[skill] >= minimum) {
            total += 1;
        }
    }
    return total;
}

int active_count(const Store &store, int skill) {
    int total = 0;
    for (map<string, User>::const_iterator it = store.users.begin(); it != store.users.end(); ++it) {
        if (is_active(it->second, skill)) {
            total += 1;
        }
    }
    return total;
}

vector<User> lookup_prefix(const Store &store, const string &prefix) {
    vector<User> hits;
    for (map<string, User>::const_iterator it = store.users.begin(); it != store.users.end(); ++it) {
        const string &uid = it->second.uid;
        if (prefix.size() <= uid.size() && uid.compare(0, prefix.size(), prefix) == 0) {
            hits.push_back(it->second);
        }
    }
    return hits;
}
