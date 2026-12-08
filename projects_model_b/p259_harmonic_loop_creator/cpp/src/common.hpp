#pragma once
#include <algorithm>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, Syntax, BadArg, NotFound, Exists, Empty, Range };

struct EngineError : std::runtime_error {
    Status status;
    const char *code;
    EngineError(Status status_value, const char *code_value)
        : std::runtime_error(code_value), status(status_value), code(code_value) {}
};

struct Chord {
    int degree;
    std::string quality;
    int beats;
};

struct Loop {
    std::string id;
    int tempo;
    int key;
    std::map<int, Chord> chords;
};

std::vector<std::string> tokenize(const std::string &line);
int parse_int(const std::string &token, int low, int high);
std::string parse_loop_id(const std::string &token);
std::string parse_quality(const std::string &token);
void expect_arity(const std::vector<std::string> &tokens, std::size_t count);

const std::vector<std::string> &qualities();
i64 quality_bonus(const std::string &quality);
Loop create_loop(const std::string &id, int tempo, int key);
Chord create_chord(int degree, const std::string &quality, int beats);
i64 chord_points(const Chord &chord);
i64 loop_score(const Loop &loop);
std::map<std::string, int> quality_counts(const Loop &loop);
bool is_dense(const Loop &loop);
std::string event_line(const std::string &loop_id, int slot, const Chord &chord);

class Registry {
public:
    bool exists(const std::string &loop_id) const;
    const Loop *get(const std::string &loop_id) const;
    Loop *get_mutable(const std::string &loop_id);
    void insert(const Loop &loop);
    void replace(const Loop &loop);
    std::vector<const Loop *> all_loops() const;
    std::size_t loop_count() const;
    int chord_count() const;
private:
    std::map<std::string, Loop> loops_;
};

class Journal {
public:
    void record(const Loop &loop);
    int depth(const std::string &loop_id) const;
    Loop rollback(const std::string &loop_id, int steps);
    void clear(const std::string &loop_id);
private:
    std::map<std::string, std::deque<Loop>> stacks_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::string create(const std::string &loop_id, int tempo, int key);
    std::string set_chord(const std::string &loop_id, int slot, int degree,
                          const std::string &quality, int beats);
    std::string remove_chord(const std::string &loop_id, int slot);
    std::string rollback(const std::string &loop_id, int steps);
    int remaining_history(const std::string &loop_id) const;
private:
    Registry &registry_;
    Journal &journal_;
};

std::vector<std::string> filter_events(const Registry &registry, const std::string &quality,
                                       int min_beats, int max_beats);
std::vector<std::string> leaderboard(const Registry &registry, int limit);

struct LoopStats {
    int count;
    int total;
    i64 mean_x10;
    i64 median_x10;
    i64 p90_x10;
    i64 score;
    std::string status;
    std::map<std::string, int> qualities;
};

std::string format_tenths(i64 value);
LoopStats compute_stats(const Loop &loop);
std::string report_line(const Loop &loop);
int dispatch(const std::vector<std::string> &tokens, Registry &registry,
             OperationEngine &operations, bool &stop);
int run();
}  // namespace engine
