#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, Syntax, Full };

struct LexError : std::runtime_error {
    std::string code;
    explicit LexError(const std::string &value)
        : std::runtime_error(value), code(value) {}
};

struct DomainError : std::runtime_error {
    explicit DomainError(const std::string &value) : std::runtime_error(value) {}
};

struct Lexed {
    std::string command;
    std::vector<std::string> fields;
};

struct Dataset {
    std::string ident;
    std::string name;
    std::vector<i64> values;
    int sensitivity = 50;
};

struct Stats {
    int n = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 mad = 0;
    int threshold = 0;
    std::vector<int> scores;
    int anomalies = 0;
    int rate = 0;
    int maxScore = 0;
    std::string status;
};

struct JournalEntry {
    std::string kind;
    std::string ident;
    Dataset snapshot;
    bool hasSnapshot = false;
};

const char *status_code(Status status);
Lexed lex_line(const std::string &line);
std::map<std::string, std::string> parse_pairs(const std::vector<std::string> &fields);
i64 decode_int(const std::string &text, i64 low, i64 high);
std::string decode_id(const std::string &text);
std::vector<i64> decode_values(const std::string &text);

Dataset build_dataset(const std::string &ident, const std::string &name,
                      const std::vector<i64> &values, int sensitivity);
Dataset clone_dataset(const Dataset &dataset);
int threshold_for(int sensitivity);
std::string classify(int score, int sensitivity);

class Registry {
  public:
    Dataset *find(const std::string &ident);
    const Dataset *find(const std::string &ident) const;
    void put(const Dataset &dataset);
    bool remove(const std::string &ident);
    bool contains(const std::string &ident) const;
    std::size_t count() const;
    std::vector<Dataset> all() const;
    std::vector<std::string> sorted_ids() const;

  private:
    std::unordered_map<std::string, Dataset> items_;
};

class Journal {
  public:
    void record_create(const std::string &ident);
    void record_update(const Dataset &dataset);
    void record_remove(const Dataset &dataset);
    std::size_t count() const;
    int rollback(Registry &registry, int steps);
    std::string latest_ident() const;

  private:
    std::vector<JournalEntry> entries_;
};

i64 integer_median(const std::vector<i64> &values);
Stats compute_stats(const Dataset &dataset);
std::vector<std::string> format_report(const Dataset &dataset, const Stats &stats);
std::string format_filter_row(const Dataset &dataset, const Stats &stats);
int metric_value(const Stats &stats, const std::string &mode);
std::string format_rank_row(int position, const Dataset &dataset, const Stats &stats,
                            const std::string &mode);

std::vector<std::string> filter_datasets(const Registry &registry,
                                         const std::map<std::string, std::string> &args);
std::vector<std::string> rank_datasets(const Registry &registry,
                                       const std::map<std::string, std::string> &args);

class OperationEngine {
  public:
    std::vector<std::string> create(const std::map<std::string, std::string> &args);
    std::vector<std::string> update(const std::map<std::string, std::string> &args);
    std::vector<std::string> remove(const std::map<std::string, std::string> &args);
    std::vector<std::string> rollback(const std::map<std::string, std::string> &args);
    Registry &registry();
    const Registry &registry() const;

  private:
    Registry registry_;
    Journal journal_;
};

std::vector<std::string> route(OperationEngine &engine, const std::string &command,
                               const std::map<std::string, std::string> &args);
int run_stream(std::istream &input, std::ostream &output);

}  // namespace engine
