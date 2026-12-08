#pragma once
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cctype>
#include <cstdint>
#include <climits>
#include <inttypes.h>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <sstream>

namespace engine {
using i64 = long long;
inline const std::string STATUS_READY = "ready";
inline const std::string STATUS_DIVING = "diving";
inline const std::string STATUS_SURFACED = "surfaced";

struct SiteProfile { i64 depth; i64 oxygen; i64 base_weight; };
struct Artifact {
    int id = 0; std::string kind; std::string site;
    i64 weight = 0; i64 value = 0; i64 turn = 0;
    bool collected = false; bool hazard = false;
};
struct RunRecord { int run = 0; i64 score = 0; i64 cargo = 0; i64 weight = 0; i64 turns = 0; };
struct Expedition {
    i64 capacity = 60; i64 oxygen = 100;
    std::string status = STATUS_READY; std::string site = "none";
    i64 depth = 0; i64 turn = 0; i64 dives = 0;
    i64 cargo_count = 0; i64 cargo_weight = 0; i64 cargo_value = 0;
    std::vector<Artifact> finds; std::vector<RunRecord> runs;
    int next_run = 1; bool initialized = false;
};
struct ParseResult {
    bool ok = false; std::map<std::string, std::string> fields; std::string bad;
};
struct Counters { i64 finds; i64 runs; i64 dives; i64 cargo_count; i64 cargo_weight; i64 cargo_value; };

std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &text, i64 &value);
ParseResult parse_kv(const std::vector<std::string> &tokens);
bool field_int(const std::map<std::string, std::string> &fields, const std::string &key,
               i64 fallback, i64 low, i64 high, i64 &out);
std::string reject_extra(const std::map<std::string, std::string> &fields,
                         std::initializer_list<std::string> allowed);
const SiteProfile *site_profile(const std::string &site);
Expedition create_expedition(i64 capacity, i64 oxygen, const Expedition *previous);
Artifact make_artifact(Expedition &state, const std::string &site);

class Registry {
public:
    explicit Registry(Expedition *state);
    void bind(Expedition *state);
    Artifact *find(int id);
    Artifact &add(const Artifact &artifact);
    void collect(Artifact &artifact);
    void archive(const RunRecord &record);
    Counters counters() const;
private:
    Expedition *state_;
};

class Journal {
public:
    void clear();
    void record(const Expedition &state);
    std::size_t size() const;
    int restore(int steps, Expedition &target);
private:
    std::vector<Expedition> entries_;
};

class Operations {
public:
    Operations(Registry &registry, Journal &journal);
    Expedition &state();
    std::vector<std::string> init(const std::vector<std::string> &args);
    std::vector<std::string> dive(const std::vector<std::string> &args);
    std::vector<std::string> collect(const std::vector<std::string> &args);
    std::vector<std::string> surface(const std::vector<std::string> &args);
    std::vector<std::string> rollback(const std::vector<std::string> &args);
private:
    void bind(Expedition state);
    Expedition state_;
    Registry &registry_;
    Journal &journal_;
};

std::vector<Artifact> top_artifacts(const std::vector<Artifact> &finds, i64 min_value, i64 limit);
std::vector<RunRecord> top_runs(const std::vector<RunRecord> &runs, i64 limit);
i64 collected_count(const std::vector<Artifact> &finds);
i64 mean_floor(const std::vector<i64> &values);
std::vector<std::string> render_report(Operations &engine, const std::vector<std::string> &args);
}
