#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status { Ok = 0, BadArg, NotFound, Empty, Range, Limit, State };

extern const std::vector<std::string> MODALITIES;
extern const std::vector<std::string> REGIONS;
extern const std::vector<std::string> LESION_TYPES;

struct Lesion {
    std::string kind;
    i64 size;
    i64 confidence;
};

struct Study {
    std::string ident;
    std::string modality;
    std::string region;
    i64 quality;
    std::vector<Lesion> lesions;
    bool analyzed;
};

Study dom_make_study(const std::string &ident, const std::string &modality,
                     const std::string &region, i64 quality);
i64 dom_lesion_points(const Lesion &lesion);
i64 dom_score(const Study &study);
std::string dom_grade(i64 score);
std::string dom_alerts(const Study &study);
std::string dom_status(const Study &study);
bool dom_has(const std::vector<std::string> &values, const std::string &token);

std::vector<std::string> lex_tokenize(const std::string &line);
bool lex_decode_id(const std::string &text, std::string &out);
bool lex_decode_uint(const std::string &text, i64 &out);
bool lex_parse_fields(const std::vector<std::string> &tokens, std::size_t start,
                      Fields &out);
bool lex_only_keys(const Fields &fields,
                   const std::vector<std::string> &required,
                   const std::vector<std::string> &optional = {});

struct Registry {
    std::unordered_map<std::string, Study> items;
    bool has(const std::string &ident) const;
    void add(const Study &study);
    Study *get(const std::string &ident);
    bool remove(const std::string &ident);
    std::size_t count() const;
    std::vector<Study> studies() const;
    std::map<std::string, i64> modality_counts() const;
    std::vector<Study> snapshot() const;
    void restore(const std::vector<Study> &studies);
};

struct Journal {
    explicit Journal(std::size_t cap = 64);
    void record(const Registry &registry);
    std::size_t depth() const;
    bool rollback(Registry &registry, i64 steps, i64 &actual, i64 &remaining);
private:
    std::size_t limit_;
    std::vector<std::vector<Study>> snapshots_;
};

struct OperationEngine {
    Registry &registry;
    Journal &journal;
    OperationEngine(Registry &reg, Journal &jr);
    std::vector<std::string> apply_register(const Fields &fields);
    std::vector<std::string> apply_find(const Fields &fields);
    std::vector<std::string> apply_analyze(const Fields &fields);
    std::vector<std::string> apply_remove(const Fields &fields);
};

struct Filter {
    std::optional<std::string> modality;
    std::optional<std::string> region;
    std::optional<std::string> status;
    std::optional<i64> min_score;
    std::optional<i64> max_score;
};

Status srch_parse_filter(const Fields &fields, Filter &filter);
std::vector<std::string> srch_filter(const Registry &registry, const Fields &fields);
std::vector<std::string> srch_leaderboard(const Registry &registry, i64 top,
                                          const Fields &fields);

std::vector<std::string> met_inspect(const Study &study);
std::vector<std::string> met_report(const Study &study);
}  // namespace engine
