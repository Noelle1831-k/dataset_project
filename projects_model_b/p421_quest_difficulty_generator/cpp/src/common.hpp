#pragma once
#include <algorithm>
#include <cstdint>
#include <exception>
#include <iostream>
#include <initializer_list>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Syntax, Duplicate, Unknown };

inline const char* status_name(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadArg: return "BAD_ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Syntax: return "SYNTAX";
        case Status::Duplicate: return "DUPLICATE";
        default: return "UNKNOWN_CMD";
    }
}

class EngineError : public std::exception {
public:
    explicit EngineError(Status status) : status_(status) {}
    Status status() const noexcept { return status_; }
    const char* what() const noexcept override { return status_name(status_); }
private:
    Status status_;
};

struct Field {
    std::string key;
    std::string value;
};

struct ParsedLine {
    std::string command;
    std::vector<Field> fields;
};

struct Quest {
    std::string qid;
    i64 power = 0;
    i64 skill = 0;
    i64 time = 240;
    i64 tier = 1;
    i64 score = 0;
    std::string grade = "EASY";
};

struct OperationResult {
    std::vector<std::string> lines;
    bool stop = false;
};

std::vector<std::string> tokenize(const std::string& line);
ParsedLine parse_line(const std::string& line);
bool has_key(const std::vector<Field>& fields, const std::string& key);
const std::string* find_value(const std::vector<Field>& fields, const std::string& key);
std::optional<i64> optional_int(const std::vector<Field>& fields, const std::string& key,
                                i64 low, i64 high);
i64 int_field(const std::vector<Field>& fields, const std::string& key, i64 low, i64 high,
              i64 fallback);
std::string parse_id(const std::string& raw);
void require_keys(const std::vector<Field>& fields, std::initializer_list<const char*> allowed);

i64 compute_score(i64 power, i64 skill, i64 time_limit, i64 tier);
std::string grade_for(i64 score);
Quest build_quest(const std::string& qid, i64 power, i64 skill, i64 time_limit, i64 tier);
Quest revise_quest(const Quest& quest, std::optional<i64> power, std::optional<i64> skill,
                   std::optional<i64> time_limit, std::optional<i64> tier);

class Registry {
public:
    bool add(const Quest& quest);
    std::optional<Quest> get(const std::string& qid) const;
    bool replace(const Quest& quest);
    std::optional<Quest> remove(const std::string& qid);
    std::vector<Quest> all() const;
    std::size_t count() const;
private:
    std::unordered_map<std::string, Quest> items_;
};

struct JournalEntry {
    std::string kind;
    std::string qid;
    Quest prior;
    bool has_prior = false;
};

class Journal {
public:
    std::size_t revision() const;
    void record_add(const std::string& qid);
    void record_delete(const Quest& quest);
    void record_modify(const Quest& quest);
    int rollback(int steps, Registry& registry);
private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationResult register_quest(const std::vector<Field>& fields);
    OperationResult update_quest(const std::vector<Field>& fields);
    OperationResult remove_quest(const std::vector<Field>& fields);
    OperationResult rollback_quest(const std::vector<Field>& fields);
    Registry& registry() { return registry_; }
    const Registry& registry() const { return registry_; }
    Journal& journal() { return journal_; }
private:
    Registry registry_;
    Journal journal_;
};

std::vector<Quest> select_quests(const Registry& registry, const std::vector<Field>& fields);
OperationResult render_filter(const Registry& registry, const std::vector<Field>& fields);

struct Stats {
    i64 count = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 min = 0;
    i64 max = 0;
};

Stats summarize(std::vector<i64> scores);
OperationResult render_report(const Registry& registry, const std::vector<Field>& fields);
}  // namespace engine
