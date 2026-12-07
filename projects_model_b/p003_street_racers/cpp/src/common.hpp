#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Racer {
    std::string rid;
    std::string crew;
    std::string klass;
    int speed = 0;
    int handling = 0;
    int nitro = 0;
    int runs = 0;
    int total = 0;
    int best = 0;
    int busts = 0;
    int last_score = 0;
    int version = 0;
};

struct RaceResult {
    std::string rid;
    std::string klass;
    int score = 0;
    int busted = 0;
};

class Registry {
public:
    struct Snapshot {
        std::vector<Racer> racers;
        std::size_t result_count = 0;
    };

    explicit Registry(int max_racers = 8);
    void reset(int max_racers);
    int limit() const;
    int count() const;
    bool add(const Racer &racer);
    Racer *find(const std::string &rid);
    const Racer *find(const std::string &rid) const;
    void record(const Racer &racer, int score, int busted);
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
    const std::vector<Racer> &all() const;
    const std::vector<RaceResult> &results() const;

private:
    int max_racers_;
    std::vector<Racer> racers_;
    std::vector<RaceResult> results_;
};

struct JournalEntry {
    std::string label;
    Registry::Snapshot state;
};

class JournalLog {
public:
    static const std::size_t LIMIT = 64;
    void clear();
    std::size_t size() const;
    void record(const std::string &label, const Registry::Snapshot &state);
    bool undo(Registry &registry, std::string &label);

private:
    std::deque<JournalEntry> entries_;
};

struct ParsedLine {
    std::string command;
    Args args;
    std::string error;
    Status status = Status::Ok;
};

ParsedLine tokenize(const std::string &raw);
bool parseInteger(const std::string &text, int low, int high, int &out);
std::optional<std::string> parseName(const std::string &text);
std::optional<std::string> decodeChoice(const std::string &text,
                                        const std::vector<std::string> &choices);
bool rejectExtra(const Args &args, const std::vector<std::string> &allowed);
bool missing(const Args &args, const std::vector<std::string> &required);

Racer makeRacer(const std::string &rid, const std::string &crew,
                const std::string &klass, int speed, int handling, int nitro);
int clampStat(int value);
int getStat(const Racer &racer, const std::string &stat);
void setStat(Racer &racer, const std::string &stat, int value);
bool invariantsHold(const Racer &racer);

int routeScore(const Racer &racer, const std::string &route, int traffic, int heat);
int bustedOn(const Racer &racer, const std::string &route, int traffic, int heat);
std::vector<std::string> registerRacer(Registry &registry, JournalLog &journal,
                                       const Args &args);
std::vector<std::string> tuneRacer(Registry &registry, JournalLog &journal,
                                   const Args &args);
std::vector<std::string> runRace(Registry &registry, JournalLog &journal,
                                 const Args &args);
std::vector<std::string> undoLast(Registry &registry, JournalLog &journal,
                                  const Args &args);

std::vector<std::string> standings(const Registry &registry, const Args &args);
std::vector<std::string> statistics(const Registry &registry, const Args &args);
}  // namespace engine
