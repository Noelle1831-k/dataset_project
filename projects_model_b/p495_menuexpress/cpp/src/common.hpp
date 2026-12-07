#ifndef MENUEXPRESS_COMMON_HPP
#define MENUEXPRESS_COMMON_HPP
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <deque>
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
enum class Status { Ok = 0, BadArg, NotFound, Empty };
enum class UndoKind { Restaurant, Dish, Menu, MenuUpdate };

struct Restaurant {
    std::string rid;
    std::string name;
    i64 fee_cents = 0;
    i64 min_cents = 0;
    i64 eta_min = 0;
};

struct Dish {
    std::string did;
    std::string rid;
    std::string name;
    i64 price_cents = 0;
    i64 prep_min = 0;
};

struct Menu {
    std::string mid;
    std::string rid;
    std::vector<std::string> dish_ids;
    std::string mode;
    i64 subtotal_cents = 0;
    i64 fee_cents = 0;
    i64 total_cents = 0;
    i64 eta_min = 0;
    std::string status = "DRAFT";
    i64 slot = -1;
};

struct Quote {
    i64 subtotal = 0;
    i64 fee = 0;
    i64 total = 0;
    i64 eta = 0;
};

struct ParsedLine {
    bool empty = false;
    bool syntax = false;
    std::string command;
    std::map<std::string, std::string> pairs;
};

struct IntResult {
    Status status = Status::BadArg;
    i64 value = 0;
};

struct StrResult {
    Status status = Status::BadArg;
    std::string value;
};

struct CsvResult {
    Status status = Status::BadArg;
    std::vector<std::string> values;
};

struct Criteria {
    bool has_rid = false;
    bool has_mode = false;
    bool has_status = false;
    std::string rid;
    std::string mode;
    std::string status;
    i64 min_total = 0;
    i64 max_total = 100000000;
    std::string sort = "id";
    i64 limit = 20;
};

struct Summary {
    i64 restaurants = 0;
    i64 dishes = 0;
    i64 menus = 0;
    i64 active = 0;
    i64 confirmed = 0;
    i64 revenue = 0;
    i64 mean_total = 0;
    i64 median_total = 0;
    i64 p90_eta = 0;
    std::string top_rid = "-";
    i64 top_revenue = 0;
};

struct UndoRecord {
    UndoKind kind = UndoKind::Restaurant;
    std::string key;
    Menu previous;
};

ParsedLine tokenize_line(const std::string &line);
Status check_schema(const std::map<std::string, std::string> &pairs,
                    const std::vector<std::string> &required,
                    const std::vector<std::string> &optional,
                    std::string &code);
IntResult decode_int(const std::string &text, i64 low, i64 high);
StrResult decode_id(const std::string &text);
StrResult decode_name(const std::string &text);
StrResult decode_enum(const std::string &text,
                      const std::vector<std::string> &allowed);
CsvResult decode_csv(const std::string &text, std::size_t limit);

Restaurant make_restaurant(const std::string &rid, const std::string &name,
                           i64 fee, i64 minimum, i64 eta);
Dish make_dish(const std::string &did, const std::string &rid,
               const std::string &name, i64 price, i64 prep);
Menu make_menu(const std::string &mid, const std::string &rid,
               const std::vector<std::string> &dish_ids,
               const std::string &mode, const Quote &quote);
Menu clone_menu(const Menu &menu);
Quote quote_build(const Restaurant &restaurant,
                  const std::vector<Dish> &dishes, const std::string &mode);
bool transition_allowed(const std::string &current, const std::string &target);

class Repository {
public:
    void add_restaurant(const Restaurant &restaurant);
    bool has_restaurant(const std::string &rid) const;
    const Restaurant *get_restaurant(const std::string &rid) const;
    void add_dish(const Dish &dish);
    bool has_dish(const std::string &did) const;
    const Dish *get_dish(const std::string &did) const;
    std::size_t dish_count(const std::string &rid) const;
    void add_menu(const Menu &menu);
    bool has_menu(const std::string &mid) const;
    Menu *get_menu(const std::string &mid);
    const Menu *get_menu(const std::string &mid) const;
    void remove_restaurant(const std::string &rid);
    void remove_dish(const std::string &did);
    void remove_menu(const std::string &mid);
    void restore_menu(const Menu &menu);
    std::vector<Menu> all_menus() const;
    Summary counts() const;

private:
    std::unordered_map<std::string, Restaurant> restaurants_;
    std::unordered_map<std::string, Dish> dishes_;
    std::unordered_map<std::string, Menu> menus_;
    std::unordered_map<std::string, std::vector<std::string>> rid_dishes_;
};

class Journal {
public:
    void record_register(const std::string &rid);
    void record_dish(const std::string &did);
    void record_build(const std::string &mid);
    void record_update(const Menu &menu);
    std::size_t depth() const;
    i64 sequence() const;
    int rollback(int steps, Repository &repository);

private:
    void push(UndoKind kind, const std::string &key, const Menu &previous);
    std::deque<UndoRecord> entries_;
    i64 sequence_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Repository &repository, Journal &journal);
    std::vector<std::string> register_command(
        const std::map<std::string, std::string> &pairs);
    std::vector<std::string> add_dish_command(
        const std::map<std::string, std::string> &pairs);
    std::vector<std::string> build_command(
        const std::map<std::string, std::string> &pairs);
    std::vector<std::string> update_command(
        const std::map<std::string, std::string> &pairs);

private:
    Repository &repository_;
    Journal &journal_;
};

Status parse_criteria(const std::map<std::string, std::string> &pairs,
                      Criteria &criteria);
bool menu_predicate(const Menu &menu, const Criteria &criteria);
bool menu_less(const Menu &left, const Menu &right, const std::string &sort);
std::vector<std::string> search_command(
    const Repository &repository, const std::map<std::string, std::string> &pairs);

i64 median_value(std::vector<i64> values);
i64 percentile_90(std::vector<i64> values);
Summary summarize(const Repository &repository);
std::vector<std::string> report_command(
    const Repository &repository, const std::map<std::string, std::string> &pairs);

std::vector<std::string> rollback_command(
    Journal &journal, Repository &repository,
    const std::map<std::string, std::string> &pairs);
std::vector<std::string> dispatch(
    const std::string &command, const std::map<std::string, std::string> &pairs,
    Repository &repository, OperationEngine &engine, Journal &journal);
void run(std::istream &input);
}  // namespace engine
#endif
