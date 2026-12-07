#include "app.hpp"
using namespace std;

int compareIds(const string &left, const string &right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int storeCount(const Store &store) {
    return (int)store.profiles.size();
}

bool storeExists(const Store &store, const string &id) {
    for (size_t i = 0; i < store.profiles.size(); ++i) {
        if (store.profiles[i].id == id) {
            return true;
        }
    }
    return false;
}

Profile *findProfile(Store &store, const string &id) {
    for (size_t i = 0; i < store.profiles.size(); ++i) {
        if (store.profiles[i].id == id) {
            return &store.profiles[i];
        }
    }
    return nullptr;
}

const Profile *findProfile(const Store &store, const string &id) {
    for (size_t i = 0; i < store.profiles.size(); ++i) {
        if (store.profiles[i].id == id) {
            return &store.profiles[i];
        }
    }
    return nullptr;
}

void storePut(Store &store, const Profile &profile) {
    Profile *existing = findProfile(store, profile.id);
    if (existing != nullptr) {
        *existing = profile;
    } else {
        store.profiles.push_back(profile);
    }
}

bool storeRemove(Store &store, const string &id) {
    for (size_t i = 0; i < store.profiles.size(); ++i) {
        if (store.profiles[i].id == id) {
            store.profiles.erase(store.profiles.begin() + (int)i);
            return true;
        }
    }
    return false;
}

vector<Profile> allProfiles(const Store &store) {
    vector<Profile> rows = store.profiles;
    sort(rows.begin(), rows.end(), [](const Profile &left, const Profile &right) {
        return compareIds(left.id, right.id) < 0;
    });
    return rows;
}

void storeSnapshot(const Store &store, Store &out) {
    out.profiles = store.profiles;
}

void storeRestore(Store &store, const Store &snapshot) {
    store.profiles = snapshot.profiles;
}
