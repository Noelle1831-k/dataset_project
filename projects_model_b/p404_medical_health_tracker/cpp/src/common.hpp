#ifndef P404_COMMON_HPP
#define P404_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using FieldMap = std::map<std::string, std::string>;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Exists,
    NoRecord,
    Full,
    Range,
    Syntax,
};

const char *status_text(Status status);
constexpr int kMaxUsers = 100;
constexpr int kMaxRecords = 256;
const std::vector<std::string> &metric_order();

struct Record {
    std::string metric;
    i64 value;
    int seq;
};

struct User {
    std::string uid;
    std::string name;
    int age;
    std::string sex;
    std::vector<Record> records;
    int next_seq = 1;
};

struct ParsedLine {
    std::string command;
    FieldMap fields;
};

struct ValueUser {
    i64 value;
    const User *user;
};

bool is_identifier(const std::string &text, std::size_t max_length);
bool decode_int(const std::string &text, i64 &out);
bool metric_bounds(const std::string &metric, i64 &low, i64 &high);
Status check_metric(const std::string &metric, i64 value);
Status parse_line(const std::string &line, ParsedLine &out);
Status validate_keys(const FieldMap &fields,
                     std::initializer_list<const char *> required,
                     std::initializer_list<const char *> optional = {});

User build_user(const std::string &uid, const std::string &name,
                int age, const std::string &sex);
User clone_user(const User &source);
Status add_record(User &user, const std::string &metric, i64 value);
Record *latest_record(User &user, const std::string &metric);
const Record *latest_record(const User &user, const std::string &metric);

class Registry {
public:
    int count() const;
    int total_records() const;
    bool has(const std::string &uid) const;
    User *find(const std::string &uid);
    const User *find(const std::string &uid) const;
    Status add(const User &user);
    Status remove(const std::string &uid);
    std::vector<const User *> all_users() const;
    std::map<std::string, User> clone_users() const;
    void replace_users(const std::map<std::string, User> &snapshot);

private:
    std::unordered_map<std::string, User> users_;
};

class JournalLog {
public:
    explicit JournalLog(Registry &registry, std::size_t limit = 64);
    std::size_t depth() const;
    void capture();
    bool rollback(int steps);
    void reset();

private:
    Registry &registry_;
    std::size_t limit_;
    std::deque<std::map<std::string, User>> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::vector<std::string> handle(const ParsedLine &parsed);

private:
    using Handler = std::vector<std::string> (OperationEngine::*)(const FieldMap &);
    std::vector<std::string> register_user(const FieldMap &fields);
    std::vector<std::string> log_metric(const FieldMap &fields);
    std::vector<std::string> update_metric(const FieldMap &fields);
    std::vector<std::string> remove_user(const FieldMap &fields);
    std::vector<std::string> filter_users(const FieldMap &fields);
    std::vector<std::string> leaderboard(const FieldMap &fields);
    std::vector<std::string> report_user(const FieldMap &fields);
    std::vector<std::string> rollback(const FieldMap &fields);

    Registry &registry_;
    JournalLog &journal_;
    std::map<std::string, Handler> handlers_;
};

i64 average_metric(const User &user, const std::string &metric);
std::map<std::string, int> metric_counts(const User &user);
i64 median(const std::vector<i64> &values);
i64 percentile(const std::vector<i64> &values, int basis_points);
int risk_score(const std::map<std::string, i64> &averages,
               const std::map<std::string, int> &counts);
std::string build_report(const User &user);
std::string format_rank(int rank, const User &user, i64 average);

std::vector<ValueUser> latest_pairs(const Registry &registry,
                                    const std::string &metric);
std::vector<std::string> filter_rows(const Registry &registry,
                                     const std::string &metric,
                                     i64 low, i64 high,
                                     const std::string &order);
std::vector<std::string> leaderboard_rows(const Registry &registry,
                                          const std::string &metric, int top);

}  // namespace engine

#endif
