#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace app {

const int MAX_REQ = 1024;
const int MAX_EMP = 256;
const int DEFAULT_LIMIT = 30;

enum Kind { KIND_ANNUAL = 0, KIND_SICK = 1, KIND_UNPAID = 2 };
enum Status { ST_PENDING = 0, ST_APPROVED = 1, ST_REJECTED = 2 };

struct Request {
    int id;
    std::string emp;
    int days;
    int start;
    int kind;
    int status;
    int priority;
    Request();
    Request(int rid, const std::string& owner, int d, int s, int k, int p);
    int end_day() const;
    Request snapshot() const;
};

struct Employee {
    std::string emp;
    int limit;
    int used;
    Employee();
    Employee(const std::string& owner, int cap);
    int available() const;
};

struct Store {
    std::vector<Request> requests;
    std::vector<Employee> employees;
    int next_id;
    Store();
    Request* find_req(int rid);
    Employee* find_emp(const std::string& emp);
    Employee* ensure_emp(const std::string& emp);
    bool insert_req(const Request& row);
    bool remove_req(int rid);
    int count_status(int status) const;
};

struct Entry {
    std::string action;
    Request row;
    std::string emp;
    int old_limit;
    bool has_row;
    Entry();
};

struct History {
    std::vector<Entry> entries;
    int seq;
    History();
    void push(const Entry& entry);
    int size() const;
    bool pop(Entry& out);
};

typedef std::vector<std::string> Tokens;
typedef std::vector<std::string> Lines;

Tokens tokenize(const std::string& line);
bool parse_int(const std::string& tok, int lo, int hi, int& out);
bool valid_emp(const std::string& tok);
int parse_kind(const std::string& tok);
int parse_status(const std::string& tok);
int parse_filter(const std::string& tok, bool kind_domain, bool& ok);
const char* kind_name(int kind);
const char* status_name(int status);

void cmd_add(Store& st, History& hist, const Tokens& tk, Lines& out);
void cmd_update(Store& st, History& hist, const Tokens& tk, Lines& out);
void cmd_del(Store& st, History& hist, const Tokens& tk, Lines& out);
void cmd_approve(Store& st, History& hist, const Tokens& tk, Lines& out);
void cmd_reject(Store& st, History& hist, const Tokens& tk, Lines& out);
void cmd_setlimit(Store& st, History& hist, const Tokens& tk, Lines& out);

void cmd_history(Store& st, History& hist, const Tokens& tk, Lines& out);
void apply_undo(Store& st, History& hist, const Tokens& tk, Lines& out);

void cmd_get(Store& st, const Tokens& tk, Lines& out);
void cmd_list(Store& st, const Tokens& tk, Lines& out);
void cmd_status(Store& st, const Tokens& tk, Lines& out);
void cmd_balance(Store& st, const Tokens& tk, Lines& out);

void cmd_top(Store& st, const Tokens& tk, Lines& out);

void cmd_stats(Store& st, const Tokens& tk, Lines& out);
void cmd_window(Store& st, const Tokens& tk, Lines& out);

void dispatch(Store& st, History& hist, const Tokens& tk, Lines& out, bool& quit);
Lines run_stream(const std::string& text);

}  // namespace app

#endif
