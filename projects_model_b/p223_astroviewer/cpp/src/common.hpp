#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <deque>
#include <map>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

enum class Kind { Star, Planet, Galaxy, Nebula, Cluster };

constexpr int KIND_COUNT = 5;
constexpr i64 RA_MIN = 0;
constexpr i64 RA_MAX = 35999;
constexpr i64 DEC_MIN = -9000;
constexpr i64 DEC_MAX = 9000;
constexpr i64 MAG_MIN = -500;
constexpr i64 MAG_MAX = 600;
constexpr i64 VISIBLE_MAG = 60;
constexpr i64 PLANET_MAG_LO = -50;
constexpr i64 PLANET_MAG_HI = 120;
constexpr i64 OUTLIER_DELTA = 250;
constexpr i64 CAPACITY = 400;
constexpr i64 JOURNAL_LIMIT = 2048;
constexpr i64 ROLLBACK_MAX = 100;
constexpr i64 LIMIT_MAX = 400;
constexpr i64 TOP_MAX = 50;

struct Entity {
    std::string oid;
    std::string name;
    Kind kind = Kind::Star;
    i64 ra = 0;
    i64 dec = 0;
    i64 mag = 0;
};

struct FieldValue {
    bool is_text = false;
    std::string text;
    i64 number = 0;
};

struct Fault {
    std::string code;
};

[[noreturn]] void fail(const std::string &code);
std::string to_upper(const std::string &text);
std::string itos(i64 value);

namespace lex {
std::vector<std::string> tokenize(const std::string &line);
i64 decode_int(const std::string &raw, i64 lo, i64 hi);
std::string decode_id(const std::string &raw);
std::string decode_word(const std::string &raw);
Kind decode_kind(const std::string &raw);
std::map<std::string, std::string> parse_pairs(
    const std::vector<std::string> &tokens,
    const std::vector<std::string> &allowed);
void require_keys(const std::map<std::string, std::string> &pairs,
                  const std::vector<std::string> &keys);
}  // namespace lex

namespace dom {
extern const std::vector<std::string> REGISTER_KEYS;
extern const std::vector<std::string> UPDATE_FIELDS;
const char *kind_name(Kind kind);
Kind kind_from_index(int index);
int kind_index(Kind kind);
Status parse_kind(const std::string &raw, Kind &out);
void check_invariants(const Entity &ent);
Entity build_entity(const std::map<std::string, std::string> &pairs);
FieldValue decode_field(const std::string &field, const std::string &raw);
Entity apply_field(const Entity &ent, const std::string &field, const FieldValue &value);
std::string render_value(const FieldValue &value);
bool is_visible(const Entity &ent);
std::string render_row(const Entity &ent);
}  // namespace dom

namespace reg {
class Registry {
public:
    explicit Registry(i64 capacity = CAPACITY);
    i64 size() const { return live_; }
    bool is_full() const { return live_ >= capacity_; }
    const Entity *get(const std::string &oid) const;
    void insert(const Entity &ent);
    Entity drop(const std::string &oid);
    void replace(const Entity &ent);
    std::vector<std::string> live_ids() const;
    std::vector<Entity> all_entities() const;
    i64 count_of(Kind kind) const;

private:
    std::map<std::string, Entity> items_;
    std::map<Kind, i64> counts_;
    i64 capacity_;
    i64 live_ = 0;
};
}  // namespace reg

namespace jrn {
class Journal {
public:
    explicit Journal(reg::Registry &registry, i64 limit = JOURNAL_LIMIT);
    void record_insert(const std::string &oid);
    void record_patch(const Entity &before);
    void record_delete(const Entity &before);
    std::vector<std::string> rollback(const std::vector<std::string> &tokens);
    i64 depth() const { return static_cast<i64>(entries_.size()); }

private:
    struct Entry {
        char action;
        std::string oid;
        bool has_before = false;
        Entity before;
    };
    void push(const Entry &entry);
    void replay(const Entry &entry);

    reg::Registry &registry_;
    std::deque<Entry> entries_;
    i64 limit_;
};
}  // namespace jrn

namespace ops {
std::vector<std::string> do_register(reg::Registry &registry, jrn::Journal &journal,
                                     const std::vector<std::string> &tokens);
std::vector<std::string> do_update(reg::Registry &registry, jrn::Journal &journal,
                                   const std::vector<std::string> &tokens);
std::vector<std::string> do_remove(reg::Registry &registry, jrn::Journal &journal,
                                   const std::vector<std::string> &tokens);
std::vector<std::string> do_rollback(jrn::Journal &journal,
                                     const std::vector<std::string> &tokens);
}  // namespace ops

namespace srch {
struct FilterSpec {
    bool has_kind = false;
    Kind kind = Kind::Star;
    i64 maglo = MAG_MIN;
    i64 maghi = MAG_MAX;
    i64 declo = DEC_MIN;
    i64 dechi = DEC_MAX;
    i64 limit = LIMIT_MAX;
    std::string mode = "mag";
};

FilterSpec parse_filter(const std::vector<std::string> &tokens);
std::vector<Entity> apply_filter(const reg::Registry &registry, const FilterSpec &spec);
std::vector<std::string> run_filter(const reg::Registry &registry,
                                    const std::vector<std::string> &tokens);
std::vector<std::string> run_top(const reg::Registry &registry,
                                 const std::vector<std::string> &tokens);
std::vector<Entity> rank_entities(const reg::Registry &registry, const std::string &metric);
bool filter_less(const Entity &left, const Entity &right, const std::string &mode);
bool rank_less(const Entity &left, const Entity &right, const std::string &metric);
}  // namespace srch

namespace met {
struct Report {
    i64 total = 0;
    i64 counts[KIND_COUNT] = {0, 0, 0, 0, 0};
    i64 mean_x100 = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 visible = 0;
    i64 outliers = 0;
};

i64 trunc_div(i64 num, i64 den);
i64 median_of(const std::vector<i64> &values);
i64 percentile_of(const std::vector<i64> &values, i64 pct);
Status evaluate(const reg::Registry &registry, Report &report);
std::vector<std::string> run_report(const reg::Registry &registry,
                                    const std::vector<std::string> &tokens);
}  // namespace met

}  // namespace engine
