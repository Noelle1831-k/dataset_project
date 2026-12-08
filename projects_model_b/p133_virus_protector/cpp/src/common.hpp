#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class StatusCode { Ok = 0, BadArg, NotFound, Exists, State, Policy, Empty };
enum class ArtifactState { Active, Quarantined };

struct Threat {
    std::string id;
    std::string zone;
    i64 risk;
    i64 threats;
    i64 scans;
    bool quarantined;
};

struct Snapshot {
    bool exists;
    Threat value;
};

struct SearchResult {
    StatusCode status;
    std::vector<Threat> rows;
};

struct Metrics {
    i64 total;
    i64 active;
    i64 quarantined;
    i64 avg;
    i64 median;
    i64 p90;
    i64 min;
    i64 max;
    i64 threats;
    i64 high;
    i64 zones;
};

std::vector<std::string> lex_line(const std::string &line);
bool parse_bounded(const std::string &token, i64 low, i64 high, i64 &out);
bool valid_id(const std::string &token);
bool valid_zone(const std::string &token);

Threat make_threat(const std::string &id, const std::string &zone, i64 risk);
Threat clone_threat(const Threat &item);
bool state_valid(const Threat &item);
std::string status_token(const Threat &item);
bool quarantine_trigger(i64 risk);
bool alert_trigger(i64 risk);

class Registry {
  public:
    bool add(const Threat &item);
    void replace(const Threat &item);
    bool remove(const std::string &id);
    Threat *find(const std::string &id);
    const Threat *find(const std::string &id) const;
    std::vector<Threat> all() const;
    std::size_t size() const;
    void counts(std::size_t &total, std::size_t &active,
                std::size_t &quarantined) const;
  private:
    std::unordered_map<std::string, Threat> items_;
};

class Journal {
  public:
    void push(const std::string &operation, const std::string &id,
              const Snapshot &before);
    int depth() const;
    int rollback(Registry &repo, int requested);
  private:
    struct Entry {
        std::string operation;
        std::string id;
        Snapshot before;
    };
    std::deque<Entry> entries_;
};

class Engine {
  public:
    Engine(Registry &repo, Journal &journal);
    std::string register_item(const std::vector<std::string> &args);
    std::string scan(const std::vector<std::string> &args);
    std::string quarantine(const std::vector<std::string> &args);
    std::string rollback(const std::vector<std::string> &args);
  private:
    Registry &repo_;
    Journal &journal_;
};

SearchResult filter_items(const std::vector<Threat> &items,
                          const std::vector<std::string> &args);
std::vector<Threat> top_k(const std::vector<Threat> &items, int count);

Metrics evaluate_metrics(const std::vector<Threat> &items);
std::string render_row(const Threat &item);
std::string render_rank(int position, const Threat &item);
std::vector<std::string> render_report(const Metrics &data);
}  // namespace engine
