#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <initializer_list>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

struct Token {
    std::string command;
    std::map<std::string, std::string> kv;
    std::vector<std::string> keys;
};

struct ParsedLine {
    enum class Kind { Blank, Error, Token } kind;
    Token token;
};

struct Employee {
    std::string eid;
    std::string role;
    i64 skill = 0;
    i64 salary = 0;
    i64 load = 0;
    std::string task = "-";
    i64 rating = 0;
    i64 satisfaction = 0;
    i64 trained = 0;
    i64 assignments = 0;
    Employee() = default;
    Employee(std::string id, std::string r, i64 s, i64 pay);
    i64 performance() const;
    std::string status() const;
};

struct Snapshot {
    std::map<std::string, Employee> items;
    i64 budget = 0;
    i64 capacity = 0;
    bool initialized = false;
};

class Registry {
public:
    bool add(const Employee& employee);
    const Employee* get(const std::string& eid) const;
    Employee* get(const std::string& eid);
    bool contains(const std::string& eid) const;
    size_t count() const;
    std::vector<Employee> all() const;
    i64 payroll() const;
    Snapshot snapshot(i64 budget, i64 capacity, bool initialized) const;
    void restore(const Snapshot& snap);
private:
    std::map<std::string, Employee> items_;
};

class Journal {
public:
    void clear();
    void record(const Snapshot& snapshot);
    bool can_rewind(i64 steps) const;
    bool rewind(i64 steps, Snapshot& target);
    size_t size() const;
private:
    std::vector<Snapshot> snapshots_;
};

struct FilterSpec {
    bool has_role = false;
    std::string role;
    bool has_min_skill = false;
    i64 min_skill = 0;
    bool has_max_salary = false;
    i64 max_salary = 1000;
    bool has_max_load = false;
    i64 max_load = 100;
    bool has_min_perf = false;
    i64 min_perf = 0;
};

struct LeaderSpec {
    i64 top = 5;
    std::string metric = "skill";
};

struct State {
    Registry registry;
    i64 budget = 0;
    i64 capacity = 0;
    bool initialized = false;
    Snapshot snapshot() const;
    void restore(const Snapshot& snap);
};

enum class Status { Ok, Syntax, BadArg, Range, State, NotFound, Dup, Capacity, Budget, Journal };
struct Result {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

ParsedLine parse_line(const std::string& line);
bool parse_int(const std::string& value, i64 low, i64 high, i64& out);
std::optional<std::string> parse_id(const std::string& value);
std::optional<std::string> parse_task(const std::string& value);
std::optional<std::string> parse_role(const std::string& value);
bool only_keys(const Token& token, std::initializer_list<const char*> allowed);
bool require_keys(const Token& token, std::initializer_list<const char*> required);

std::optional<Employee> build_employee(const std::string& eid, const std::string& role, i64 skill, i64 salary);
std::string format_employee(const Employee& employee);

bool matches(const Employee& employee, const FilterSpec& spec);
std::vector<Employee> filter_employees(const std::vector<Employee>& employees, const FilterSpec& spec);
i64 metric_value(const Employee& employee, const std::string& metric);
std::vector<Employee> leaderboard(const std::vector<Employee>& employees, const LeaderSpec& spec);

i64 median(std::vector<i64> values);
i64 percentile(std::vector<i64> values, i64 percent);
std::vector<std::string> summary_lines(const State& state);
std::vector<std::string> employee_lines(const Employee& employee);
std::vector<std::string> filter_lines(const std::vector<Employee>& rows);
std::vector<std::string> leader_lines(const std::vector<Employee>& rows, const LeaderSpec& spec);

class OperationEngine {
public:
    Result initialize(i64 budget, i64 capacity);
    Result hire(const std::string& eid, const std::string& role, i64 skill, i64 salary);
    Result train(const std::string& eid, i64 points);
    Result assign(const std::string& eid, const std::string& task, i64 load);
    Result review(const std::string& eid, i64 rating);
    Result rollback(i64 steps);
    Result report_summary() const;
    Result report_employee(const std::string& eid) const;
    Result report_filter(const FilterSpec& spec) const;
    Result report_leader(const LeaderSpec& spec) const;
private:
    State state_;
    Journal journal_;
    Result fail(Status status) const;
    Result ok(std::vector<std::string> lines) const;
};

std::string status_code(Status status);
}  // namespace engine
