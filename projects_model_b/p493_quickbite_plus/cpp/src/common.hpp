#ifndef QUICKBITE_COMMON_HPP
#define QUICKBITE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, DupId, NotFound, Empty, Budget, NoMatch, Internal };

const char *statusName(Status status);

inline constexpr i64 kMinPrice = 0;
inline constexpr i64 kMaxPrice = 200000;
inline constexpr i64 kMinRating = 0;
inline constexpr i64 kMaxRating = 10000;
inline constexpr i64 kMinPrep = 1;
inline constexpr i64 kMaxPrep = 180;
inline constexpr i64 kMaxCount = 12;
inline constexpr i64 kDeliveryFee = 499;
inline constexpr i64 kPremiumRating = 9000;
inline constexpr i64 kPremiumPrice = 1500;

struct Dish {
    std::string id;
    std::string restaurant;
    i64 price = 0;
    i64 rating = 0;
    i64 prep = 0;
    std::string cuisine;
    std::string diet;
    int active = 1;

    i64 value() const;
    Dish clone() const;
    std::string render(int rank = -1) const;
};

struct Plan {
    std::string user;
    std::vector<std::string> items;
    i64 spend = 0;
    i64 fee = 0;
    i64 total = 0;
    i64 value = 0;
    std::string mode;

    Plan clone() const;
};

struct Snapshot {
    std::vector<Dish> dishes;
    std::vector<Plan> plans;
};

namespace lexer {
bool decodeInt(const std::string &text, i64 low, i64 high, i64 &out);
bool decodeToken(const std::string &text, int low, int high, std::string &out);
bool parseLine(const std::string &raw, std::string &command,
               std::map<std::string, std::string> &pairs);
bool onlyKeys(const std::map<std::string, std::string> &pairs,
              std::initializer_list<const char *> allowed);
bool requireKeys(const std::map<std::string, std::string> &pairs,
                 std::initializer_list<const char *> required);
}  // namespace lexer

namespace domain {
bool buildDish(const std::map<std::string, std::string> &pairs, Dish &out);
bool isPremium(const Dish &dish);
}  // namespace domain

class Registry {
public:
    bool add(const Dish &dish);
    const Dish *get(const std::string &id) const;
    Dish *getMutable(const std::string &id);
    bool remove(const std::string &id);
    void setPlan(const Plan &plan);
    std::vector<Dish> activeDishes() const;
    std::vector<Dish> orderedDishes() const;
    std::size_t dishCount() const;
    std::size_t planCount() const;
    void noteCommand();
    void noteMutation();
    i64 commandCount() const;
    i64 mutationCount() const;
    Snapshot capture() const;
    void restore(const Snapshot &snapshot);

private:
    std::unordered_map<std::string, Dish> dishes_;
    std::unordered_map<std::string, Plan> plans_;
    i64 commands_ = 0;
    i64 mutations_ = 0;
};

class Journal {
public:
    void record(const Snapshot &snapshot);
    std::size_t size() const;
    i64 rollbacks() const;
    std::size_t rollback(Registry &reg, std::size_t steps);

private:
    std::deque<Snapshot> history_;
    i64 rollbackCount_ = 0;
};

namespace search {
struct Selection {
    std::vector<Dish> chosen;
    i64 spend = 0;
    i64 value = 0;
};

std::vector<Dish> filterDishes(const Registry &reg, i64 maxPrice, i64 minRating,
                               const std::string &cuisine, const std::string &diet,
                               int active, const std::string &sortName,
                               const std::string &order);
Selection selectPlan(const Registry &reg, i64 budget, i64 count,
                     const std::string &cuisine, const std::string &diet, i64 fee);
}  // namespace search

class OperationEngine {
public:
    OperationEngine(Registry &reg, Journal &log);
    Status dispatch(const std::string &command,
                    const std::map<std::string, std::string> &pairs,
                    std::vector<std::string> &lines);

private:
    Status registerDish(const std::map<std::string, std::string> &pairs,
                        std::vector<std::string> &lines);
    Status updateDish(const std::map<std::string, std::string> &pairs,
                      std::vector<std::string> &lines);
    Status removeDish(const std::map<std::string, std::string> &pairs,
                      std::vector<std::string> &lines);
    Status filterDishes(const std::map<std::string, std::string> &pairs,
                        std::vector<std::string> &lines);
    Status plan(const std::map<std::string, std::string> &pairs,
                std::vector<std::string> &lines);
    Status rollback(const std::map<std::string, std::string> &pairs,
                    std::vector<std::string> &lines);
    Status report(const std::map<std::string, std::string> &pairs,
                  std::vector<std::string> &lines);

    Registry &reg_;
    Journal &log_;
};

namespace metrics {
std::vector<std::string> reportLines(const Registry &reg, const Journal &log);
}  // namespace metrics

}  // namespace engine

#endif
