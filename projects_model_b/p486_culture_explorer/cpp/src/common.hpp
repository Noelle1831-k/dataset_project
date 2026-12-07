#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty };

struct Item {
    std::string id;
    std::string title;
    std::string medium;
    std::string culture;
    i64 year = 0;
    i64 score = 0;
    std::string line() const;
};

const std::vector<std::string>& media();
bool medium_ok(const std::string& value);
bool parse_entity(const std::vector<std::string>& args, Item& out);
std::vector<std::string> tokenize(const std::string& line);
bool valid_id(const std::string& token);
bool parse_bound(const std::string& token, i64 low, i64 high, i64& out);
std::string canonical_command(const std::vector<std::string>& tokens);

struct Registry {
    std::unordered_map<std::string, Item> items;
    bool add(const Item& item);
    Item* get(const std::string& id);
    const Item* get(const std::string& id) const;
    bool remove(const std::string& id);
    std::vector<Item> all() const;
    std::size_t size() const;
    std::size_t culture_count() const;
    std::map<std::string, Item> snapshot() const;
    void restore(const std::map<std::string, Item>& image);
};

struct Journal {
    std::vector<std::map<std::string, Item>> snapshots;
    void record(const Registry& registry);
    bool undo(Registry& registry, i64 count);
    std::size_t depth() const;
};

struct Ops {
    Registry& registry;
    Journal& journal;
    std::string register_item(const std::vector<std::string>& args);
    std::string update(const std::vector<std::string>& args);
    std::string remove_item(const std::vector<std::string>& args);
    std::string rollback(const std::vector<std::string>& args);
};

std::vector<std::string> filter_items(const Registry& registry,
    const std::vector<std::string>& args);
std::vector<std::string> leaderboard(const Registry& registry,
    const std::vector<std::string>& args);
std::string report(const Registry& registry);
std::string inspect(const Registry& registry, const std::vector<std::string>& args);
}
