#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Employee {
    std::string ident;
    std::string role;
    int skill = 0;
    int morale = 70;
    int load = 0;
};

struct Reply {
    Status status;
    std::string line;
};

struct FilterSpec {
    std::string role;
    i64 minimum = 0;
    std::string order;
    int limit = 0;
};

class Registry {
public:
    bool add(const Employee &employee);
    Employee *find(const std::string &ident);
    const Employee *find(const std::string &ident) const;
    std::size_t count() const;
    std::vector<Employee> all() const;
    std::vector<Employee> snapshot() const;
    void restore(const std::vector<Employee> &saved);

private:
    std::map<std::string, Employee> items_;
};

class Journal {
public:
    explicit Journal(std::size_t limit = 200);
    void record(const std::vector<Employee> &snapshot);
    std::size_t depth() const;
    int restore(Registry &registry, int steps);

private:
    std::deque<std::vector<Employee>> entries_;
    std::size_t limit_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    Reply apply(const std::string &command, const std::vector<std::string> &args);

private:
    Reply hire(const std::vector<std::string> &args);
    Reply assign(const std::vector<std::string> &args);
    Reply feedback(const std::vector<std::string> &args);
    Reply train(const std::vector<std::string> &args);
    Reply rollback(const std::vector<std::string> &args);
    Registry &registry_;
    Journal &journal_;
};

extern const std::vector<std::string> ROLES;
extern const std::vector<std::string> COMMANDS;
extern const std::vector<std::string> EXITS;

std::vector<std::string> lex_split(const std::string &line);
std::string lex_command(const std::vector<std::string> &tokens);
bool lex_parse_int(const std::string &token, i64 low, i64 high, i64 &value);
bool lex_valid_id(const std::string &token);
bool lex_parse_kv(const std::vector<std::string> &tokens,
                  const std::vector<std::string> &allowed,
                  std::map<std::string, std::string> &values);

bool dom_valid_role(const std::string &role);
int dom_clamp(i64 value, int low, int high);
Employee dom_make_employee(const std::string &ident,
                           const std::string &role, int skill);
i64 dom_efficiency(const Employee &employee);
std::string dom_load_status(const Employee &employee);
std::string dom_band_for(i64 efficiency);

std::vector<std::string> srch_filter(const Registry &registry,
                                     const std::vector<std::string> &args);
Status srch_parse_filter(const std::vector<std::string> &args,
                         FilterSpec &spec, std::string &error);

std::string met_report(const Registry &registry,
                       const std::vector<std::string> &args);
}
