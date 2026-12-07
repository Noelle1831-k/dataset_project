#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

constexpr i64 PRI_MIN = 1;
constexpr i64 PRI_MAX = 5;
constexpr i64 DUR_MIN = 5;
constexpr i64 DUR_MAX = 480;
constexpr i64 DUE_MIN = 0;
constexpr i64 DUE_MAX = 365;
constexpr std::size_t TAG_MAX = 12;
constexpr std::size_t ID_MAX = 16;

struct Decoded {
    bool ok;
    i64 value;
    std::string error;
};

struct WordResult {
    bool ok;
    std::string value;
    std::string error;
};

struct PairSet {
    bool ok = true;
    std::vector<std::pair<std::string, std::string> > items;
    std::string error;

    bool has(const std::string &key) const {
        for (const auto &item : items) {
            if (item.first == key) {
                return true;
            }
        }
        return false;
    }

    const std::string *find(const std::string &key) const {
        for (const auto &item : items) {
            if (item.first == key) {
                return &item.second;
            }
        }
        return NULL;
    }
};

std::vector<std::string> splitTokens(const std::string &line);
std::string commandOf(const std::vector<std::string> &tokens);
Decoded parseInt(const std::string &raw, i64 lo, i64 hi, const std::string &name);
WordResult parseWord(const std::string &raw, const std::string &name, std::size_t limit);
PairSet parsePairs(const std::vector<std::string> &tokens,
                   const std::vector<std::string> &allowed);

struct Task {
    std::string tid;
    i64 pri;
    i64 dur;
    i64 due;
    std::string tag;

    Task() : pri(0), dur(0), due(0) {}
    Task(const std::string &id, i64 priority, i64 duration, i64 deadline,
         const std::string &label)
        : tid(id), pri(priority), dur(duration), due(deadline), tag(label) {}

    i64 score() const;
    std::string band() const;
    Task clone() const;
};

i64 taskScore(const Task &task);
bool taskLess(const Task &left, const Task &right);
std::string fieldError(const std::string &name, i64 value, i64 lo, i64 hi);
std::string checkInvariants(const Task &task);
void countBands(const std::vector<Task> &tasks, i64 counts[4]);

class Registry {
  public:
    Registry();

    std::size_t size() const;
    bool has(const std::string &tid) const;
    const Task *get(const std::string &tid) const;
    bool insert(const Task &task);
    bool replace(const Task &task);
    bool erase(const std::string &tid, Task *removed);
    std::vector<Task> all() const;
    std::vector<Task> snapshot() const;
    std::size_t restore(const std::vector<Task> &tasks);
    i64 totalDuration() const;
    const std::array<i64, 6> &priCounts() const;
    const std::map<std::string, i64> &tagCounts() const;

  private:
    void bumpTag(const std::string &tag, i64 delta);

    std::unordered_map<std::string, Task> tasks_;
    i64 totalDur_;
    std::array<i64, 6> priCounts_;
    std::map<std::string, i64> tagCounts_;
};

class JournalLog {
  public:
    static constexpr std::size_t LIMIT = 32;

    JournalLog();
    std::size_t depth() const;
    void record(const std::vector<Task> &tasks, i64 revision);
    bool rollback(std::size_t steps, std::vector<Task> *out, i64 *revision);
    std::vector<std::pair<std::size_t, i64> > replayed() const;
    void clear();

  private:
    std::deque<std::pair<std::vector<Task>, i64> > entries_;
};

struct Outcome {
    bool ok;
    std::vector<std::string> lines;
    std::string code;

    Outcome() : ok(false) {}
};

class OperationEngine {
  public:
    OperationEngine();

    Outcome add(const PairSet &args);
    Outcome update(const PairSet &args);
    Outcome remove(const PairSet &args);
    Outcome plan(const PairSet &args);
    Outcome rollback(const PairSet &args);
    Registry &registry();
    const Registry &registry() const;
    JournalLog &journal() const;
    i64 revision() const;
    i64 alerts() const;

  private:
    void mutate();

    Registry registry_;
    mutable JournalLog journal_;
    i64 revision_;
    i64 alerts_;
};

struct FilterSpec {
    bool hasPriMin = false;
    bool hasDueMax = false;
    bool hasTag = false;
    i64 priMin = PRI_MIN;
    i64 dueMax = DUE_MAX;
    std::string tag;
};

bool decodeFilter(const PairSet &args, FilterSpec *spec, std::string *error);
bool matches(const Task &task, const FilterSpec &spec);
std::vector<Task> filterTasks(std::vector<Task> tasks, const FilterSpec &spec);
std::vector<Task> topK(const std::vector<Task> &tasks, std::size_t k);
void renderFilter(const std::vector<Task> &hits, std::vector<std::string> *out);

struct Stats {
    std::size_t count;
    i64 total;
    i64 mean;
    i64 median;
    i64 p90;
    i64 overdue;
    i64 bands[4];
};

Stats aggregate(const std::vector<Task> &tasks);
void reportLines(const std::vector<Task> &tasks, std::vector<std::string> *out);
std::string renderError(const std::string &code, const std::string &detail);

}  // namespace engine
