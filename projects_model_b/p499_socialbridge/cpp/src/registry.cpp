#include "common.hpp"

using namespace std;

namespace engine {
static vector<string> orderedKeys(const unordered_map<string, Profile> &rows) {
    vector<string> keys;
    for (const auto &item : rows) keys.push_back(item.first);
    sort(keys.begin(), keys.end());
    return keys;
}

Profile *Registry::findUser(const string &uid) {
    auto found = users.find(uid);
    return found == users.end() ? nullptr : &found->second;
}

void Registry::addUser(const Profile &profile) {
    users[profile.id] = profile;
}

void Registry::replaceUser(const Profile &profile) {
    users[profile.id] = profile;
}

int Registry::removeUser(const string &uid) {
    int dropped = 0;
    vector<string> doomed;
    for (const auto &item : requests) {
        if (item.second.mentor == uid || item.second.mentee == uid) doomed.push_back(item.first);
    }
    for (const string &rid : doomed) {
        requests.erase(rid);
        ++dropped;
    }
    users.erase(uid);
    return dropped;
}

Request *Registry::findRequest(const string &rid) {
    auto found = requests.find(rid);
    return found == requests.end() ? nullptr : &found->second;
}

void Registry::addRequest(const Request &request) {
    requests[request.rid] = request;
}

Request *Registry::pairRequest(const string &mentor, const string &mentee) {
    for (auto &item : requests) {
        Request &request = item.second;
        if (request.mentor == mentor && request.mentee == mentee &&
            (request.status == REQUEST_PENDING || request.status == REQUEST_ACCEPTED)) {
            return &request;
        }
    }
    return nullptr;
}

i64 Registry::statusCount(const string &status) const {
    i64 count = 0;
    for (const auto &item : requests) {
        if (item.second.status == status) ++count;
    }
    return count;
}

i64 Registry::acceptedFor(const string &uid) const {
    i64 count = 0;
    for (const auto &item : requests) {
        if (item.second.mentor == uid && item.second.status == REQUEST_ACCEPTED) ++count;
    }
    return count;
}

i64 Registry::declinedFor(const string &uid) const {
    i64 count = 0;
    for (const auto &item : requests) {
        if (item.second.mentor == uid && item.second.status == REQUEST_DECLINED) ++count;
    }
    return count;
}

string Registry::nextRequestId() const {
    i64 highest = 0;
    for (const auto &item : requests) {
        const string &rid = item.first;
        if (rid.size() < 2 || rid[0] != 'R') continue;
        bool digits = true;
        for (size_t index = 1; index < rid.size(); ++index) {
            if (!isdigit(static_cast<unsigned char>(rid[index]))) digits = false;
        }
        if (!digits) continue;
        i64 value = stoll(rid.substr(1));
        if (value > highest) highest = value;
    }
    return "R" + to_string(highest + 1);
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    for (const string &key : orderedKeys(users)) snap.users.push_back(users.at(key));
    vector<string> requestKeys;
    for (const auto &item : requests) requestKeys.push_back(item.first);
    sort(requestKeys.begin(), requestKeys.end());
    for (const string &key : requestKeys) snap.requests.push_back(requests.at(key));
    return snap;
}

void Registry::restore(const Snapshot &snap) {
    users.clear();
    requests.clear();
    for (const Profile &profile : snap.users) users[profile.id] = profile;
    for (const Request &request : snap.requests) requests[request.rid] = request;
}
}  // namespace engine
