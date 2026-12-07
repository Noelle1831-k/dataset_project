#include "common.hpp"

using namespace std;
using namespace engine;

string Registry::entryKey(const string &user, const string &book) {
    return user + "\x1f" + book;
}

Profile *Registry::findProfile(const string &user) {
    auto found = profiles_.find(user);
    return found == profiles_.end() ? nullptr : &found->second;
}

const Profile *Registry::findProfile(const string &user) const {
    auto found = profiles_.find(user);
    return found == profiles_.end() ? nullptr : &found->second;
}

Entry *Registry::findEntry(const string &user, const string &book) {
    auto found = entries_.find(entryKey(user, book));
    return found == entries_.end() ? nullptr : &found->second;
}

const Entry *Registry::findEntry(const string &user, const string &book) const {
    auto found = entries_.find(entryKey(user, book));
    return found == entries_.end() ? nullptr : &found->second;
}

void Registry::putProfile(const Profile &profile) {
    profiles_[profile.user] = profile;
}

void Registry::removeProfile(const string &user) {
    profiles_.erase(user);
}

void Registry::putEntry(const Entry &entry) {
    entries_[entryKey(entry.user, entry.book)] = entry;
}

void Registry::removeEntry(const string &user, const string &book) {
    entries_.erase(entryKey(user, book));
}

vector<Entry> Registry::entriesFor(const string &user) const {
    vector<Entry> rows;
    for (const auto &pair : entries_) {
        if (pair.second.user == user) {
            rows.push_back(pair.second);
        }
    }
    sort(rows.begin(), rows.end(), [](const Entry &left, const Entry &right) {
        return left.book < right.book;
    });
    return rows;
}

vector<Profile> Registry::allProfiles() const {
    vector<Profile> rows;
    for (const auto &pair : profiles_) {
        rows.push_back(pair.second);
    }
    sort(rows.begin(), rows.end(), [](const Profile &left, const Profile &right) {
        return left.user < right.user;
    });
    return rows;
}

Counts Registry::counts() const {
    Counts result;
    result.profiles = static_cast<i64>(profiles_.size());
    result.books = static_cast<i64>(entries_.size());
    for (const auto &pair : entries_) {
        if (pair.second.status == 2) {
            result.read += 1;
        } else if (pair.second.status == 1) {
            result.reading += 1;
        } else {
            result.want += 1;
        }
    }
    return result;
}
