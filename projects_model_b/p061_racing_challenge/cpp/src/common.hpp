#ifndef RACING_COMMON_HPP
#define RACING_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Params = std::unordered_map<std::string, std::string>;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Duplicate,
    Range,
    Unknown,
    Syntax
};

std::string status_text(Status code);

struct ProtocolError : std::exception {
    Status code;
    explicit ProtocolError(Status value) : code(value) {}
    const char* what() const noexcept override { return "protocol error"; }
};

struct Racer {
    std::string racer_id;
    std::string track;
    std::string vehicle;
    i64 skill = 0;
    i64 fuel = 0;
    i64 boost = 0;
    i64 progress = 0;
    std::string status = "active";
    i64 elapsed = 0;
    i64 finish_tick = 0;
};

Racer make_racer(const std::string& racer_id,
                 const std::string& track,
                 const std::string& vehicle,
                 i64 skill,
                 i64 fuel,
                 i64 boost);
bool invariant(const Racer& racer);
bool is_active(const Racer& racer);
i64 tick_power(Racer& racer);
void advance_one(Racer& racer, i64 tick);
std::string racer_line(const Racer& racer);

class Registry {
public:
    void add(const Racer& racer);
    Racer* get(const std::string& racer_id);
    const Racer* get(const std::string& racer_id) const;
    bool contains(const std::string& racer_id) const;
    Racer remove(const std::string& racer_id);
    std::vector<Racer*> all();
    std::vector<const Racer*> view() const;
    std::size_t count() const;
    std::size_t active_count() const;
    std::size_t finished_count() const;
    std::vector<Racer> snapshot() const;
    void replace(const std::vector<Racer>& racers);

private:
    std::unordered_map<std::string, Racer> items_;
};

struct Frame {
    std::vector<Racer> racers;
    i64 tick = 0;
};

class Journal {
public:
    void record(const std::vector<Racer>& racers, i64 tick);
    std::size_t size() const;
    Frame restore(std::size_t steps);
    void clear();

private:
    std::vector<Frame> frames_;
};

class OperationEngine {
public:
    std::vector<std::string> register_racer(const Params& params);
    std::vector<std::string> tune(const Params& params);
    std::vector<std::string> advance(const Params& params);
    std::vector<std::string> remove(const Params& params);
    std::vector<std::string> rollback(const Params& params);

    Registry& registry() { return registry_; }
    const Registry& registry() const { return registry_; }
    i64 tick() const { return tick_; }

private:
    void capture();
    Registry registry_;
    Journal journal_;
    i64 tick_ = 0;
};

void tokenize(const std::string& line, std::string& name, Params& params);
i64 parse_int(const std::string& raw, i64 low, i64 high);
std::string parse_id(const std::string& raw);
std::string parse_choice(const std::string& raw, const std::vector<std::string>& choices);
void require_params(const Params& params, const std::vector<std::string>& keys);
void reject_extra(const Params& params, const std::vector<std::string>& allowed);

std::vector<std::string> leaderboard(Registry& registry, const Params& params);
std::vector<std::string> report(Registry& registry, const Params& params, i64 tick);

}  // namespace engine

#endif
