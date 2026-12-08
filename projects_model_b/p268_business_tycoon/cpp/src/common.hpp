#pragma once

#include <algorithm>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
    Ok,
    BadArg,
    Type,
    Range,
    Uninit,
    NotFound,
    Exists,
    Limit,
    Empty,
    Unknown
};

const char *status_code(Status status);

struct Failure {
    Status status;
    explicit Failure(Status value) : status(value) {}
};

constexpr i64 MAX_STAFF = 96;
constexpr i64 MAX_SKILL = 100;
constexpr i64 MAX_SALARY = 100000;
constexpr i64 MAX_CAPITAL = 1000000000;
constexpr int JOURNAL_LIMIT = 512;
constexpr i64 MAX_ID_LEN = 24;

struct Employee {
    std::string id;
    std::string role;
    i64 skill = 0;
    i64 salary = 0;
};

struct State {
    i64 capital = 0;
    i64 turn = 0;
    bool initialized = false;
    i64 total_revenue = 0;
    i64 total_cost = 0;
    std::unordered_map<std::string, Employee> employees;
};

struct Snapshot {
    i64 capital = 0;
    i64 turn = 0;
    bool initialized = false;
    i64 total_revenue = 0;
    i64 total_cost = 0;
    std::unordered_map<std::string, Employee> employees;
};

void reset_state(State &state, i64 capital);
Snapshot snapshot_state(const State &state);
void restore_state(State &state, const Snapshot &snapshot);
void ensure_initialized(const State &state);
Employee create_employee(const std::string &id, const std::string &role,
                         const std::string &skill, const std::string &salary);
i64 validate_capital(const std::string &text);
std::string canonical(const Employee &employee);

bool split_line(const std::string &raw, std::string &command,
                std::vector<std::string> &tokens);
void decode_fields(const std::vector<std::string> &tokens,
                   std::unordered_map<std::string, std::string> &fields);
void require_fields(const std::unordered_map<std::string, std::string> &fields,
                    std::initializer_list<const char *> required,
                    std::initializer_list<const char *> optional = {});
i64 parse_int(const std::string &text, i64 low, i64 high);
std::string parse_id(const std::string &text);
std::string parse_choice(const std::string &text,
                         std::initializer_list<const char *> choices);

class Registry {
  public:
    explicit Registry(std::unordered_map<std::string, Employee> &items);
    const Employee *find(const std::string &id) const;
    Employee *find(const std::string &id);
    bool add(const Employee &employee);
    bool remove(const std::string &id, Employee &removed);
    std::vector<Employee> all() const;
    i64 count() const;
    i64 role_count(const std::string &role) const;
    i64 payroll() const;

  private:
    std::unordered_map<std::string, Employee> *items_;
};

class JournalLog {
  public:
    void record(const State &state);
    Snapshot rollback(i64 steps);
    void clear();
    std::size_t count() const;

  private:
    std::vector<Snapshot> snapshots_;
};

class OperationEngine {
  public:
    explicit OperationEngine(JournalLog &journal);
    static i64 capacity(const std::vector<Employee> &employees);
    std::string hire(State &state, Registry &registry, const Employee &employee);
    std::string update(State &state, Registry &registry, const std::string &id,
                       bool has_skill, i64 skill, bool has_salary, i64 salary);
    std::string remove(State &state, Registry &registry, const std::string &id);
    std::vector<std::string> step(State &state, Registry &registry, i64 demand,
                                  i64 price, i64 marketing);

  private:
    JournalLog &journal_;
};

std::vector<Employee> filter_staff(const std::vector<Employee> &employees,
                                   const std::string &role);
std::vector<Employee> sort_staff(const std::vector<Employee> &employees,
                                 const std::string &sort_key);
std::vector<Employee> leaderboard(const std::vector<Employee> &employees,
                                  const std::string &role,
                                  const std::string &sort_key, i64 top);

i64 integer_mean(const std::vector<i64> &values);
i64 lower_median(const std::vector<i64> &values);

struct Metrics {
    i64 mean_skill = 0;
    i64 median_salary = 0;
    i64 capacity = 0;
};

Metrics evaluate_metrics(const Registry &registry, i64 capacity);
std::vector<std::string> report_lines(const State &state, const Registry &registry,
                                      i64 capacity, const std::string &role,
                                      const std::string &sort_key, i64 top);

} // namespace engine
