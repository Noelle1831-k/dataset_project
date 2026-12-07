#pragma once

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int MAX_EMPLOYEES = 128;
constexpr int MAX_REQUESTS = 512;
constexpr int MAX_SNAPSHOTS = 24;
constexpr int MAX_ARGS = 16;

const std::string PENDING = "PENDING";
const std::string APPROVED = "APPROVED";
const std::string REJECTED = "REJECTED";
const std::string CANCELLED = "CANCELLED";

enum class Status {
    Ok = 0, BadArg, Syntax, NotFound, Duplicate, Balance,
    State, Overlap, Empty, Limit, Unknown
};

struct CommandError {
    Status code;
    explicit CommandError(Status value) : code(value) {}
};

const char *status_text(Status status);

using Args = std::unordered_map<std::string, std::string>;

struct Tokens {
    bool blank = false;
    std::string command;
    std::vector<std::string> raw;
};

struct Employee {
    std::string emp;
    std::string name;
    std::string dept;
    i64 balance = 0;
    i64 used = 0;
};

struct Request {
    std::string req;
    std::string emp;
    i64 start = 0;
    i64 start_ord = 0;
    i64 days = 0;
    std::string reason;
    std::string status;
    std::string manager;
    std::string note;
};

struct Registry {
    std::unordered_map<std::string, Employee> employees;
    std::unordered_map<std::string, Request> requests;

    void add_employee(const Employee &employee);
    void add_request(const Request &request);
    const Employee &find_employee(const std::string &emp) const;
    Employee &find_employee(const std::string &emp);
    const Request &find_request(const std::string &req) const;
    Request &find_request(const std::string &req);
    std::map<std::string, i64> counts_by_status() const;
};

struct Journal {
    std::vector<Registry> entries;
    void record(const Registry &registry);
    int depth() const;
    int rollback(int steps, Registry &registry);
};

struct OperationEngine {
    Registry registry;
    Journal journal;

    std::vector<std::string> register_employee(const Args &args);
    std::vector<std::string> request_vacation(const Args &args);
    std::vector<std::string> decide(const Args &args);
    std::vector<std::string> cancel(const Args &args);
    std::vector<std::string> rollback(const Args &args);
};

Tokens tokenize_line(const std::string &line);
Args parse_args(const std::vector<std::string> &raw);
void require_keys(const Args &args, std::initializer_list<std::string> required,
                  std::initializer_list<std::string> optional = {});
i64 parse_i64(const std::string &text, i64 low, i64 high);
bool valid_text(const std::string &text, std::size_t maximum);
std::string parse_text(const std::string &text, std::size_t maximum);
i64 date_ordinal(i64 year, i64 month, i64 day);
i64 parse_date(const std::string &text);

Employee build_employee(const std::string &emp, const std::string &name,
                        const std::string &dept, i64 balance);
Request build_request(const std::string &req, const std::string &emp,
                      const std::string &start, i64 days, const std::string &reason);
i64 request_end(const Request &request);
i64 employee_capacity(const Employee &employee);
std::string parse_status(const std::string &value);
std::string parse_decision(const std::string &value);

std::vector<std::string> filter_requests(const Registry &registry, const Args &args);
std::vector<std::string> render_report(const Registry &registry, const Args &args);
i64 basis_points(i64 used, i64 capacity);

}  // namespace engine
