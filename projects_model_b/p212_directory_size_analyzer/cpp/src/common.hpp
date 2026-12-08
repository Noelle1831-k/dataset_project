#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using std::map;
using std::string;
using std::vector;

enum class Status {
    Ok = 0,
    Syntax,
    BadArg,
    Range,
    NotFound,
    Existing,
    Empty,
    Limit,
    ArgRequired,
    DupKey
};

struct CliError {
    Status code;
    string detail;
};

const char *status_text(Status code);

/* lexer */
void lex_tokenize(const string &line, string &cmd, vector<string> &tokens);
map<string, string> lex_pairs(const vector<string> &tokens, const vector<string> &allowed);
i64 lex_int(const string &raw, const string &name, i64 low, i64 high);
string lex_id(const string &raw);
string lex_path(const string &raw);
string lex_tier(const string &raw);
string lex_status(const string &raw);
string lex_choice(const string &raw, const string &name, const vector<string> &choices);

/* domain */
inline constexpr const char *STATUS_ACTIVE = "active";
inline constexpr const char *STATUS_ARCHIVED = "archived";
inline constexpr const char *DEFAULT_TIER = "misc";
inline constexpr i64 BYTES_MAX = 2000000000000LL;
inline constexpr i64 FILES_MAX = 100000000LL;
inline constexpr i64 DEPTH_MAX = 64;
inline constexpr i64 LIMIT_MAX = 50;
inline constexpr std::size_t MAX_ENTITIES = 128;

struct Entity {
    string id;
    string path;
    string tier;
    i64 bytes = 0;
    i64 files = 0;
    i64 depth = 0;
    string status;
};

Entity dom_build(const map<string, string> &pairs);
Entity dom_update(const Entity &base, const map<string, string> &pairs);
void dom_check(const Entity &entity);
i64 dom_share_bp(i64 bytes, i64 total);
bool dom_is_archived(const Entity &entity);

/* registry */
class Registry {
public:
    i64 count() const;
    const Entity *get(const string &id) const;
    const Entity &require(const string &id) const;
    void add(const Entity &entity);
    void replace(const Entity &entity);
    Entity remove(const string &id);
    vector<Entity> snapshot() const;
    void restore(const vector<Entity> &snapshot);
    vector<Entity> sorted_entities() const;
    i64 total_bytes() const;

private:
    std::unordered_map<string, Entity> items_;
    i64 total_ = 0;
};

/* journal */
class JournalLog {
public:
    i64 depth() const;
    void push(const string &label, const vector<Entity> &snapshot);
    string rollback(Registry &registry, i64 steps);
    vector<string> labels() const;

private:
    std::deque<std::pair<string, vector<Entity>>> frames_;
};

/* ops */
i64 ops_journal_steps_max();
string ops_pressure(i64 total);

class OperationEngine {
public:
    Registry registry;
    JournalLog journal;

    string register_entity(const map<string, string> &pairs);
    string update_entity(const map<string, string> &pairs);
    string remove_entity(const map<string, string> &pairs);
    string rollback(const map<string, string> &pairs);
};

/* search */
struct Criteria {
    bool has_tier = false;
    string tier;
    bool has_status = false;
    string status;
    i64 min_bytes = 0;
    i64 max_bytes = BYTES_MAX;
    bool has_depth = false;
    i64 depth = 0;
    string sort = "bytes";
    string order = "desc";
    i64 limit = 5;
};

struct FilterResult {
    vector<std::pair<i64, Entity>> rows;
    i64 count = 0;
    i64 total = 0;
};

Criteria search_parse(const map<string, string> &pairs);
bool search_matches(const Entity &entity, const Criteria &criteria);
vector<Entity> search_order(const vector<Entity> &entities, const string &sort_key,
                            const string &order);
FilterResult search_filter(const Registry &registry, const map<string, string> &pairs);
vector<Entity> search_ancestors(const Registry &registry);
std::pair<i64, i64> search_rank(const Registry &registry, const string &id);

/* metrics */
struct Stats {
    i64 count = 0;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 max = 0;
    i64 min = 0;
    i64 outliers = 0;
    i64 tiers = 0;
};

Stats met_compute(const vector<Entity> &entities, i64 total);
vector<string> met_report(const Registry &registry, const string &pressure);
vector<string> met_filter(const Registry &registry, const map<string, string> &pairs);
string met_inspect(const Registry &registry, const string &id);

}  // namespace engine
