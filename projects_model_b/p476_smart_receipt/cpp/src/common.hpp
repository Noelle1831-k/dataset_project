#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Syntax,
    Exists,
    Unknown,
};

inline constexpr i64 MAX_AMOUNT = 100000000;
inline constexpr i64 MIN_DATE = 20000101;
inline constexpr i64 MAX_DATE = 21001231;
inline constexpr std::size_t MAX_TOKENS = 12;

inline const std::vector<std::string> CATEGORY_ORDER = {
    "FOOD", "TRAVEL", "OFFICE", "UTILITY", "OTHER"
};

struct Receipt {
    std::string id;
    std::string merchant;
    std::string category;
    i64 amount = 0;
    i64 date = 0;
};

class Registry {
 public:
    bool has(const std::string &identifier) const;
    const Receipt *find(const std::string &identifier) const;
    void add(const Receipt &receipt);
    void replace(const Receipt &receipt);
    bool remove(const std::string &identifier);
    std::vector<const Receipt *> values() const;
    std::size_t count() const;
    std::map<std::string, Receipt> snapshot() const;
    void restore(const std::map<std::string, Receipt> &state);

 private:
    std::map<std::string, Receipt> items_;
};

class Journal {
 public:
    explicit Journal(std::size_t capacity = 900);
    bool record(const Registry &registry);
    bool rollback(Registry &registry, i64 steps);
    std::size_t depth() const;

 private:
    std::deque<std::map<std::string, Receipt>> snapshots_;
    std::size_t capacity_;
};

std::vector<std::string> lexSplit(const std::string &line);
Status lexTokenize(const std::string &line, Fields &fields);
Status lexParseInt(const std::string &value, i64 low, i64 high, i64 &out);
bool lexValidDate(i64 date);
Status lexValidateId(const std::string &value, std::string &out);
Status lexValidateMerchant(const std::string &value, std::string &out);
Status lexCategory(const std::string &value, std::string &out);
Status lexSort(const std::string &value, std::string &out);
Status lexOrder(const std::string &value, std::string &out);
std::string statusName(Status status);

Status domBuild(const Fields &fields, Receipt &out);
Status domUpdate(const Receipt &base, const Fields &fields, Receipt &out);
std::string domMoney(i64 cents);
std::string domLine(const Receipt &receipt);

Status opsRegister(Registry &registry, Journal &journal, const Fields &fields,
                   std::string &line);
Status opsUpdate(Registry &registry, Journal &journal, const Fields &fields,
                 std::string &line);
Status opsRemove(Registry &registry, Journal &journal, const Fields &fields,
                 std::string &line);
Status opsInspect(const Registry &registry, const Fields &fields, Receipt &out);
Status opsRollback(Registry &registry, Journal &journal, const Fields &fields,
                   std::string &line);

struct Selection {
    std::vector<const Receipt *> rows;
};

Status srchFilter(const Registry &registry, const Fields &fields, Selection &out);

std::vector<std::string> metReport(const Registry &registry);

}
