#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Code { Ok, BadArg, NotFound, Conflict, Empty, State, Syntax, Unknown };

struct Asset {
    std::string id;
    std::string kind;
    std::string status;
    i64 palette = 0;
    i64 complexity = 0;
    i64 score = 0;
    i64 rev = 1;
};

struct Fields {
    std::vector<std::pair<std::string, std::string>> data;
    bool has(const std::string& key) const;
    std::string get(const std::string& key) const;
};

struct Parsed {
    bool ok = false;
    std::string cmd;
    Fields fields;
};

Parsed parse_line(const std::string& line);
bool decode_int(const std::string& raw, i64& value);
std::string upper_copy(const std::string& text);
std::string normalize_id(const std::string& raw);
std::string code_name(Code code);
bool is_kind(const std::string& value);
bool is_status(const std::string& value);
bool valid_transition(const std::string& from, const std::string& to);
Asset build_asset(const std::string& id, const Fields& fields, Code& code);
Asset apply_update(const Asset& asset, const Fields& fields, Code& code);
i64 alert_weight(const Asset& asset);

struct Registry {
    std::map<std::string, Asset> items;
    i64 alerts = 0;
    bool add(const Asset& asset);
    const Asset* get(const std::string& id) const;
    Asset* mutable_get(const std::string& id);
    void put(const Asset& asset);
    bool remove(const std::string& id);
    std::vector<Asset> all_assets() const;
    std::map<std::string, i64> status_counts() const;
};

struct Journal {
    struct Snap {
        bool existed = false;
        Asset prior;
    };
    std::map<std::string, std::vector<Snap>> history;
    void record(const std::string& id, bool existed, const Asset* prior);
    std::size_t depth(const std::string& id) const;
    bool rollback(const std::string& id, i64 steps, Registry& registry);
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    Code register_asset(const Fields& fields, std::vector<std::string>& lines);
    Code update_asset(const Fields& fields, std::vector<std::string>& lines);
    Code remove_asset(const Fields& fields, std::vector<std::string>& lines);
    Code rollback_asset(const Fields& fields, std::vector<std::string>& lines);
    Code inspect(const Fields& fields, Asset& result) const;
    Registry& registry() { return registry_; }
private:
    Registry& registry_;
    Journal& journal_;
};

Code filter_assets(const Registry& registry, const Fields& fields, std::vector<std::string>& lines);
Code make_leaderboard(const Registry& registry, const Fields& fields, std::vector<std::string>& lines);
std::string format_asset(const Asset& asset);
std::string format_rank(i64 rank, const Asset& asset);
i64 floor_mean(const std::vector<i64>& values);
i64 median(std::vector<i64> values);
std::string report(const Registry& registry);

}  // namespace engine
