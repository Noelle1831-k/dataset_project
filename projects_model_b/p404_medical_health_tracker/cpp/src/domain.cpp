#include "common.hpp"

namespace engine {
using namespace std;

const char *status_text(Status status) {
    switch (status) {
        case Status::Syntax: return "ERR SYNTAX";
        case Status::BadArg: return "ERR ARG";
        case Status::Range: return "ERR RANGE";
        case Status::NotFound: return "ERR NOT_FOUND";
        case Status::Exists: return "ERR EXISTS";
        case Status::NoRecord: return "ERR NO_RECORD";
        case Status::Full: return "ERR FULL";
        case Status::Empty: return "EMPTY";
        case Status::Ok: break;
    }
    return "OK";
}

const vector<string> &metric_order() {
    static const vector<string> order = {
        "steps", "sleep", "nutrition", "stress", "exercise"
    };
    return order;
}

bool metric_bounds(const string &metric, i64 &low, i64 &high) {
    static const map<string, pair<i64, i64>> ranges = {
        {"steps", {0, 50000}},
        {"sleep", {0, 1440}},
        {"nutrition", {0, 10000}},
        {"stress", {0, 100}},
        {"exercise", {0, 1440}},
    };
    auto found = ranges.find(metric);
    if (found == ranges.end()) {
        return false;
    }
    low = found->second.first;
    high = found->second.second;
    return true;
}

Status check_metric(const string &metric, i64 value) {
    i64 low = 0;
    i64 high = 0;
    if (!metric_bounds(metric, low, high)) {
        return Status::BadArg;
    }
    return value < low || value > high ? Status::Range : Status::Ok;
}

User build_user(const string &uid, const string &name, int age,
                const string &sex) {
    User user;
    user.uid = uid;
    user.name = name;
    user.age = age;
    user.sex = sex;
    user.next_seq = 1;
    return user;
}

User clone_user(const User &source) {
    User copy = source;
    copy.records = source.records;
    return copy;
}

Status add_record(User &user, const string &metric, i64 value) {
    if (static_cast<int>(user.records.size()) >= kMaxRecords) {
        return Status::Full;
    }
    user.records.push_back(Record{metric, value, user.next_seq});
    user.next_seq += 1;
    return Status::Ok;
}

Record *latest_record(User &user, const string &metric) {
    for (int index = static_cast<int>(user.records.size()) - 1; index >= 0; --index) {
        if (user.records[static_cast<size_t>(index)].metric == metric) {
            return &user.records[static_cast<size_t>(index)];
        }
    }
    return nullptr;
}

const Record *latest_record(const User &user, const string &metric) {
    for (int index = static_cast<int>(user.records.size()) - 1; index >= 0; --index) {
        if (user.records[static_cast<size_t>(index)].metric == metric) {
            return &user.records[static_cast<size_t>(index)];
        }
    }
    return nullptr;
}

}  // namespace engine
