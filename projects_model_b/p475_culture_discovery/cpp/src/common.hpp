#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <iostream>
#include <initializer_list>
#include <limits>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>

namespace engine {
using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status {
    Ok,
    BadArg,
    NotFound,
    Conflict,
    Range,
    Empty,
    Unknown,
};

constexpr i64 kLandmarkThreshold = 9000;
constexpr i64 kFeaturedThreshold = 7000;

struct Item {
    std::string ident;
    std::string region;
    std::string medium;
    std::string title;
    i64 score = 0;
    i64 year = 0;
    std::vector<std::string> tags;
};

std::string status_name(Status status);
bool lex_parse(const std::string& line, std::string& command, Fields& fields);
bool lex_check_keys(const Fields& fields, std::initializer_list<const char*> allowed);
bool lex_slug(const std::string& text, std::size_t width, std::string& output);
bool lex_int(const std::string& text, i64 minimum, i64 maximum, i64& output);
bool lex_tags(const std::string& text, std::vector<std::string>& output);

Status dom_build(const Fields& fields, Item& item);
Status dom_revise(const Item& source, const Fields& fields, Item& item);
std::string dom_tag_text(const Item& item);
std::string dom_line(const Item& item);

struct Registry {
    std::map<std::string, Item> items;
    std::map<std::string, std::set<std::string>> regions;
    std::map<std::string, std::set<std::string>> media;

    void link(const Item& item);
    void unlink(const Item& item);
    bool add(const Item& item);
    const Item* get(const std::string& ident) const;
    bool replace(const Item& item);
    bool remove(const std::string& ident);
    std::vector<Item> all_items() const;
    std::vector<Item> candidates(const std::string* region, const std::string* medium) const;
    std::map<std::string, Item> snapshot() const;
    void restore(const std::map<std::string, Item>& source);
    std::size_t count() const;
};

struct Journal {
    std::vector<std::map<std::string, Item>> snapshots;

    void seed(const std::map<std::string, Item>& initial);
    int record(const std::map<std::string, Item>& snapshot);
    int current() const;
    bool contains(i64 version) const;
    std::map<std::string, Item> replay(int version) const;
};

struct Engine {
    Registry registry;
    Journal journal;

    Engine();
    Status reg(const Fields& fields, std::string& message);
    Status update(const Fields& fields, std::string& message);
    Status remove(const Fields& fields, std::string& message);
    Status rollback(const Fields& fields, std::string& message);
};

std::string ops_tier(i64 score);

std::size_t reg_count(const Registry& registry);
const Item* reg_find(const Registry& registry, const std::string& ident);
bool reg_add(Registry& registry, const Item& item);
bool reg_replace(Registry& registry, const Item& item);
bool reg_remove(Registry& registry, const std::string& ident);
void reg_restore(Registry& registry, const std::map<std::string, Item>& source);

int jrn_record(Journal& journal, const std::map<std::string, Item>& snapshot);
int jrn_current(const Journal& journal);
bool jrn_contains(const Journal& journal, i64 version);
std::map<std::string, Item> jrn_replay(const Journal& journal, int version);

Status ops_register(Engine& engine, const Fields& fields, std::string& message);
Status ops_update(Engine& engine, const Fields& fields, std::string& message);
Status ops_remove(Engine& engine, const Fields& fields, std::string& message);
Status ops_rollback(Engine& engine, const Fields& fields, std::string& message);

Status srch_run(const Registry& registry, const Fields& fields,
                std::size_t& matched, std::vector<Item>& rows);
Status met_report(const Registry& registry, const Fields& fields,
                  std::vector<std::string>& lines);
std::vector<std::string> met_render_search(std::size_t matched, const std::vector<Item>& rows);
}  // namespace engine
