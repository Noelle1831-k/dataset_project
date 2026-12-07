#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

using ll = long long;

const size_t MAX_EMPLOYEES = 64;
const size_t MAX_SKUS = 64;
const size_t MAX_HISTORY = 128;
const ll SALARY_CAP = 10000000LL;
const ll PRICE_CAP = 100000000LL;
const ll QTY_CAP = 100000LL;
const ll STEP_CAP = 1000LL;
const ll INT_LIMIT = 1000000000000000LL;
const ll LEVEL_CAP = 9LL;
const ll MARKET_UNIT = 5000LL;

struct Err {
    std::string code;
    explicit Err(const std::string &value) : code(value) {}
};

struct Employee {
    int id;
    std::string name;
    ll skill;
    ll salary;
};

struct SkuRec {
    std::string sku;
    ll qty;
    ll price;
    ll basis;
};

struct State {
    bool initialized;
    ll cash;
    ll capacity;
    ll tick;
    ll marketing;
    ll profit;
    ll revenue;
    std::vector<Employee> employees;
    std::vector<SkuRec> skus;
    State();
    void reset(ll startCash, ll cap);
    ll level() const;
    ll stockTotal() const;
    ll basisTotal() const;
    ll payroll() const;
    Employee *findEmp(int empId);
    const Employee *findEmp(int empId) const;
    SkuRec *findSku(const std::string &key);
    const SkuRec *findSku(const std::string &key) const;
    std::vector<std::string> skuKeys() const;
    std::vector<int> empIds() const;
};

struct History {
    std::vector<State> snaps;
    void clear();
    void push(const State &snapshot);
    bool pop(State &out);
    std::size_t depth() const;
};

std::vector<std::string> tokens(const std::string &line);
bool toInt(const std::string &tok, ll &out);
ll argInt(const std::vector<std::string> &toks, std::size_t index);
void need(const std::vector<std::string> &toks, std::size_t count);
ll inRange(ll value, ll lo, ll hi);
bool isWord(const std::string &tok, bool upper);
std::string nameArg(const std::string &tok);
std::string skuArg(const std::string &tok);

std::vector<std::string> hire(State &state, const std::vector<std::string> &toks);
std::vector<std::string> fire(State &state, const std::vector<std::string> &toks);
std::vector<std::string> payraise(State &state, const std::vector<std::string> &toks);
std::vector<std::string> buy(State &state, const std::vector<std::string> &toks);
std::vector<std::string> price(State &state, const std::vector<std::string> &toks);
std::vector<std::string> sell(State &state, const std::vector<std::string> &toks);
std::vector<std::string> market(State &state, const std::vector<std::string> &toks);
std::vector<std::string> step(State &state, const std::vector<std::string> &toks);

std::vector<std::string> undo(State &state, History &history, const std::vector<std::string> &toks);

std::vector<std::string> query(State &state, const std::vector<std::string> &toks);
std::vector<std::string> rankTop(State &state, const std::vector<std::string> &toks);
std::vector<std::string> stateLine(State &state, const std::vector<std::string> &toks);
std::vector<std::string> statsLine(State &state, const std::vector<std::string> &toks);
void skillProfile(const State &state, ll &mean, ll &median, ll &low, ll &high, ll &stars);

#endif
