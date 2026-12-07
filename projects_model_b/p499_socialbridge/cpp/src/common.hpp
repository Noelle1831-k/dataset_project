#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

constexpr const char *ROLE_STUDENT = "student";
constexpr const char *ROLE_PRO = "pro";
constexpr const char *REQUEST_PENDING = "pending";
constexpr const char *REQUEST_ACCEPTED = "accepted";
constexpr const char *REQUEST_DECLINED = "declined";
constexpr i64 MAX_YOE = 60;
constexpr i64 MAX_CAPACITY = 10;

enum class Status { Ok, BadArg, NotFound, Empty };

struct CommandError {
    std::string code;
    explicit CommandError(const std::string &value) : code(value) {}
};

struct Args {
    std::map<std::string, std::string> values;
    bool has(const std::string &key) const;
    const std::string &get(const std::string &key) const;
};

struct Line {
    bool blank;
    std::string command;
    Args args;
};

struct Profile {
    std::string id;
    std::string name;
    std::string role;
    std::string field;
    std::string city;
    i64 yoe = 0;
    i64 capacity = 0;
    bool active = true;
};

struct Request {
    std::string rid;
    std::string mentor;
    std::string mentee;
    std::string status;
};

struct Snapshot {
    std::vector<Profile> users;
    std::vector<Request> requests;
};

struct JournalEntry {
    std::string label;
    Snapshot snapshot;
};

Line parseLine(const std::string &raw);
i64 parseInt(const std::string &text, i64 low, i64 high);
std::string decodeEnum(const std::string &text, std::initializer_list<const char *> allowed);
std::string decodeWord(const std::string &text, std::size_t maximum);
void requireKeys(const Args &args, std::initializer_list<const char *> required,
                 std::initializer_list<const char *> optional = {});

Profile buildProfile(const std::string &uid, const std::string &name,
                     const std::string &role, const std::string &field,
                     const std::string &city, i64 yoe, i64 capacity);
Request buildRequest(const std::string &rid, const std::string &mentor,
                     const std::string &mentee);
i64 profileScore(const Profile &profile, i64 accepted, i64 declined);
std::string profileRow(const Profile &profile, i64 accepted, i64 declined);

struct Registry {
    std::unordered_map<std::string, Profile> users;
    std::unordered_map<std::string, Request> requests;

    Profile *findUser(const std::string &uid);
    void addUser(const Profile &profile);
    void replaceUser(const Profile &profile);
    int removeUser(const std::string &uid);
    Request *findRequest(const std::string &rid);
    void addRequest(const Request &request);
    Request *pairRequest(const std::string &mentor, const std::string &mentee);
    i64 statusCount(const std::string &status) const;
    i64 acceptedFor(const std::string &uid) const;
    i64 declinedFor(const std::string &uid) const;
    std::string nextRequestId() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct Journal {
    std::deque<JournalEntry> entries;
    void record(const Snapshot &snapshot, const std::string &label);
    std::size_t size() const;
    bool canRewind(i64 steps) const;
    Snapshot rewind(i64 steps);
    std::string lastLabel() const;
};

struct OperationEngine {
    Registry *registry;
    Journal *journal;

    void commit(const std::string &label);
    std::string registerProfile(const Args &args);
    std::string updateProfile(const Args &args);
    std::string removeProfile(const Args &args);
    std::string mentor(const Args &args);
    std::string requestMentor(const Args &args);
    std::string resolveMentor(const Args &args, const std::string &action);
    std::string rollback(const Args &args);
};

std::vector<std::string> runSearch(const Registry &registry, const Args &args);
i64 meanBp(const std::vector<i64> &values);
i64 medianValue(std::vector<i64> values);
i64 percentile90(std::vector<i64> values);
std::string searchSummary(i64 matched, i64 returned, const std::vector<Profile> &rows,
                          const std::vector<i64> &scores);
std::vector<std::string> renderReport(const Registry &registry);
}  // namespace engine
