#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <iterator>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

inline const std::vector<std::string> ROOTS = {"C", "D", "E", "F", "G", "A", "B"};
inline const std::vector<std::string> QUALITIES = {"maj", "min", "sus4", "min7", "dom7", "dim7"};
inline const std::map<std::string, i64> TENSION = {
    {"maj", 100}, {"min", 120}, {"sus4", 140}, {"min7", 160}, {"dom7", 180}, {"dim7", 220}};
inline const std::map<std::string, std::string> EXTENSION = {
    {"maj", "dom7"}, {"min", "min7"}, {"sus4", "maj"}, {"min7", "dim7"}, {"dom7", "sus4"}, {"dim7", "min7"}};

enum class Status { Ok, BadArg, NotFound, Empty };

struct CommandError : std::runtime_error {
    std::string code;
    explicit CommandError(const std::string &value) : std::runtime_error(value), code(value) {}
};

struct Chord {
    std::string cid;
    std::string root;
    std::string quality;
    int beats = 1;
    int seq = 0;
};

struct Filter {
    bool hasRoot = false;
    bool hasQuality = false;
    bool hasMinBeats = false;
    bool hasMaxBeats = false;
    bool hasLimit = false;
    std::string root;
    std::string quality;
    int minBeats = 1;
    int maxBeats = 16;
    int limit = 0;
    std::string sort = "id";
};

struct Registry {
    std::unordered_map<std::string, Chord> items;
    std::vector<std::string> order;
    int count() const;
    bool has(const std::string &cid) const;
    const Chord *find(const std::string &cid) const;
    std::string previous_root(const std::string &cid) const;
    Status add(const std::string &cid, const std::string &root, const std::string &quality, int beats, Chord &out);
    Status update(const std::string &cid, const std::string &field, const std::string &root,
                  const std::string &quality, int beats, Chord &out);
    Status remove(const std::string &cid);
    std::vector<Chord> snapshot() const;
    void restore(const std::vector<Chord> &state);
    void reindex();
};

struct Journal {
    std::deque<std::vector<Chord>> snapshots;
    void reset(const std::vector<Chord> &initial);
    void commit(const std::vector<Chord> &state);
    std::size_t depth() const;
    bool rollback(Registry &registry, int steps, int &countAfter);
};

struct OperationEngine {
    Registry registry;
    Journal journal;
    OperationEngine();
    std::vector<std::string> define(const std::string &cid, const std::string &root,
                                    const std::string &quality, int beats);
    std::vector<std::string> update(const std::string &cid, const std::string &field,
                                    const std::string &rawValue);
    std::vector<std::string> remove(const std::string &cid);
    std::vector<std::string> rollback(int steps);
    std::vector<std::string> suggest(const std::string &cid);
};

struct MetricRow {
    std::string cid;
    i64 tension = 0;
    i64 beats = 0;
    i64 score = 0;
};

struct MetricsSummary {
    int count = 0;
    i64 beatsTotal = 0;
    i64 averageTension = 0;
    i64 totalComplexity = 0;
    i64 medianComplexity = 0;
    std::vector<MetricRow> top;
};

struct DispatchResult {
    std::vector<std::string> lines;
    bool stop = false;
};

std::vector<std::string> lex_tokenize(const std::string &line);
std::string lex_id(const std::string &token);
std::string lex_root(const std::string &token);
std::string lex_quality(const std::string &token);
i64 lex_integer(const std::string &token, i64 low, i64 high, const std::string &code);
int lex_beats(const std::string &token);
Filter lex_filter(const std::vector<std::string> &tokens);

int dom_root_index(const std::string &root);
i64 dom_interval_bonus(const std::string &previousRoot, const std::string &root);
i64 dom_score(const std::string &root, const std::string &quality, int beats,
              const std::string &previousRoot);
Chord dom_make_chord(const std::string &cid, const std::string &root,
                     const std::string &quality, int beats, int seq);
std::string dom_row(const Chord &chord, const std::string &previousRoot);

std::vector<const Chord *> srch_select(const Registry &registry, const Filter &filter);
std::vector<std::string> srch_render(const Registry &registry, const Filter &filter);

MetricsSummary met_evaluate(const std::vector<MetricRow> &rows);
std::vector<std::string> met_render(const MetricsSummary &summary);

DispatchResult route_dispatch(const std::vector<std::string> &tokens, OperationEngine &engine);
} // namespace engine
