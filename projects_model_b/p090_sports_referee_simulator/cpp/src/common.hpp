#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

const i64 kDiscMin = 0;
const i64 kDiscMax = 10000;
const i64 kCardsThreshold = 3;
const i64 kAlertThreshold = 5000;
const i64 kCardEscalation = 900;

struct Team {
    std::string ident;
    i64 goals = 0;
    i64 discipline = 0;
    i64 cards = 0;
    i64 fouls = 0;
    i64 offsides = 0;
    i64 times = 0;
};

struct Snapshot {
    i64 tick = 0;
    i64 alerts = 0;
    i64 flags = 0;
    i64 fouls = 0;
    i64 cards = 0;
    i64 goals = 0;
    std::map<std::string, std::vector<i64> > teams;
};

struct Match {
    std::string home;
    std::string away;
    std::string mode;
    i64 tick = 0;
    i64 alerts = 0;
    i64 flags = 0;
    i64 fouls = 0;
    i64 cards = 0;
    i64 goals = 0;
    std::map<std::string, Team> teams;

    std::vector<std::string> ids() const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

extern const std::vector<std::string> kModes;
extern const std::vector<std::string> kFlagKinds;

void dom_clamp(Team &team);
bool dom_build(const std::string &home, const std::string &away,
               const std::string &mode, Match &out);
i64 dom_mode_weight(const std::string &mode);
bool dom_penalty(const std::string &kind, const std::string &mode, i64 &out);

bool lex_split(const std::string &raw, std::string &word, std::vector<std::string> &tokens);
bool lex_pairs(const std::vector<std::string> &tokens,
               const std::vector<std::string> &allowed,
               std::map<std::string, std::string> &fields, std::string &code);
bool lex_int(const std::map<std::string, std::string> &fields, const std::string &key,
             i64 low, i64 high, i64 &out, std::string &code);
bool lex_team(const std::map<std::string, std::string> &fields, const std::string &key,
              std::string &out, std::string &code);
bool lex_choice(const std::map<std::string, std::string> &fields, const std::string &key,
                const std::vector<std::string> &choices, std::string &out, std::string &code);

class Registry {
public:
    void bind(Match &match);
    void reset();
    bool has(const std::string &ident) const;
    Team *lookup(const std::string &ident);
    const Team *lookup(const std::string &ident) const;
    const std::vector<std::string> &ids() const;
    std::vector<i64> discipline_values() const;
    std::string top() const;
    i64 saturated() const;

private:
    std::vector<std::string> order_;
    std::map<std::string, Team *> teams_;
};

class JournalLog {
public:
    struct Entry {
        i64 seq = 0;
        std::string kind;
        std::string team;
        std::string mode;
        i64 tick = 0;
        i64 weight = 0;
    };

    void record(const std::string &kind, const std::string &team,
                const Match *match, i64 weight);
    void push(const Snapshot &snap, const std::string &kind);
    bool pop(Snapshot &out);
    std::size_t depth() const;
    std::size_t size() const;
    const std::vector<Entry> &entries() const;

private:
    std::vector<Entry> entries_;
    std::vector<std::pair<std::string, Snapshot> > stack_;
    i64 seq_ = 0;
};

class SearchIndex {
public:
    explicit SearchIndex(const JournalLog &journal);
    i64 count(const std::string &field, const std::string &value) const;
    i64 scan_range(i64 low, i64 high) const;
    bool matches(const std::string &field, const std::string &value,
                 const Registry &registry) const;

private:
    const JournalLog &journal_;
};

class MetricsCalculator {
public:
    explicit MetricsCalculator(const Registry &registry);
    i64 mean(const std::vector<i64> &values) const;
    i64 median(const std::vector<i64> &values) const;
    i64 maximum(const std::vector<i64> &values) const;
    i64 percentile(const std::vector<i64> &values, i64 pct) const;
    i64 spread(const std::vector<i64> &values) const;
    std::string render_stats(const Match &match, const JournalLog &journal) const;
    std::string render_query(i64 hits, const std::string &field,
                             const std::string &value) const;

private:
    const Registry &registry_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    bool attached() const;
    bool init(const std::string &home, const std::string &away, const std::string &mode,
              std::string &line, std::string &code);
    bool step(i64 count, std::string &line, std::string &code);
    bool flag(const std::string &ident, const std::string &kind,
              std::string &line, std::string &code);
    bool undo(std::string &line, std::string &code);
    bool state(std::string &line, std::string &code) const;
    const Match &match() const;

private:
    Registry &registry_;
    JournalLog &journal_;
    Match match_;
    bool has_ = false;
};

std::string jr_int(i64 value);

}  // namespace engine
