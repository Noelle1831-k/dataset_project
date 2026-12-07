#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <deque>
#include <exception>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

class CommandError : public std::exception {
public:
    explicit CommandError(std::string code) : code_(std::move(code)) {}
    const std::string &code() const { return code_; }
    const char *what() const noexcept override { return code_.c_str(); }
private:
    std::string code_;
};

struct ParsedLine {
    std::string command;
    Args args;
    std::vector<std::string> positionals;
};

std::optional<ParsedLine> parse_line(const std::string &raw);
void ensure_keys(const Args &args, const std::vector<std::string> &allowed);
std::string token_arg(const Args &args, const std::string &key, bool required,
                      const std::string &fallback = "");
i64 int_arg(const Args &args, const std::string &key, bool required, i64 fallback,
            i64 low, i64 high = std::numeric_limits<i64>::max());

struct Sighting {
    i64 id = 0;
    std::string species;
    std::string zone;
    i64 count = 0;
    i64 distance = 0;
    i64 photos = 0;
    i64 conservation = 0;
    i64 value() const;
    i64 max_shots() const;
};

i64 species_base(const std::string &species);
std::string zone_code(const std::string &zone);
Sighting create_sighting(i64 id, const std::string &species, const std::string &zone,
                         i64 count, i64 distance);

struct Registry {
    std::unordered_map<i64, Sighting> by_id;
    void clear();
    bool has(i64 id) const;
    bool add(const Sighting &item);
    Sighting *get(i64 id);
    std::vector<Sighting> all() const;
    i64 count() const;
    i64 total_value() const;
    i64 conserved_count() const;
    i64 photographed_count() const;
    std::vector<Sighting> to_state() const;
    void restore(const std::vector<Sighting> &states);
};

struct Frame {
    i64 energy = 0;
    i64 supplies = 0;
    i64 days = 0;
    i64 turn = 0;
    i64 credits = 0;
    i64 conservation = 0;
    i64 photos_total = 0;
    std::vector<Sighting> registry;
};

class JournalLog {
public:
    void clear();
    void record(const Frame &frame);
    i64 depth() const;
    std::optional<Frame> take(i64 steps);
private:
    std::deque<Frame> frames_;
};

struct SearchCriteria {
    std::optional<std::string> species;
    std::optional<std::string> zone;
    i64 min_count = 0;
    i64 min_value = 0;
    std::string sort_key = "id";
    std::string order = "asc";
    std::optional<i64> limit;
};

std::vector<Sighting> sort_sightings(const std::vector<Sighting> &items,
                                     const std::string &sort_key,
                                     const std::string &order);
std::vector<Sighting> select_sightings(const std::vector<Sighting> &items,
                                       const SearchCriteria &criteria);

class OperationEngine {
public:
    bool initialized = false;
    Registry registry;
    JournalLog journal;
    i64 energy = 0;
    i64 supplies = 0;
    i64 days = 0;
    i64 turn = 0;
    i64 credits = 0;
    i64 conservation = 0;
    i64 photos_total = 0;

    std::vector<std::string> init(const Args &args);
    std::vector<std::string> register_sighting(const Args &args);
    std::vector<std::string> act(const Args &args,
                                 const std::vector<std::string> &positionals);
    std::vector<std::string> query(const Args &args);
    std::vector<std::string> rollback(const Args &args);
    std::vector<std::string> report(const Args &args);
private:
    Frame snapshot() const;
    void restore(const Frame &frame);
    void require_resources(i64 need_energy, i64 need_supplies) const;
    std::vector<std::string> photo(const Args &args);
    std::vector<std::string> conserve(const Args &args);
};

struct Metrics {
    i64 count = 0;
    i64 total_value = 0;
    i64 mean_value = 0;
    i64 median_value = 0;
    i64 top_value = 0;
    i64 conserved = 0;
    i64 photographed = 0;
};

Metrics calculate_metrics(const std::vector<Sighting> &items);
std::vector<std::string> format_query(const std::vector<Sighting> &items);
std::vector<std::string> render_report(const OperationEngine &engine);

std::vector<std::string> dispatch(OperationEngine &engine, const ParsedLine &line,
                                  bool &should_stop);
std::string run_text(const std::string &source);
} // namespace engine
