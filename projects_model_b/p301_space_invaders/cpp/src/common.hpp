#pragma once
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class Kind { Scout, Drone, Tank };

std::string kind_name(Kind kind);
Kind kind_from_name(const std::string& name);
int kind_speed(Kind kind);
int kind_points(Kind kind);

struct ProtocolError : public std::exception {
    explicit ProtocolError(std::string value) : code(std::move(value)) {}
    const char* what() const noexcept override { return code.c_str(); }
    std::string code;
};

struct Request {
    std::string command;
    std::map<std::string, std::string> args;
};

std::vector<std::string> tokenize(const std::string& line);
Request decode_line(const std::string& line);
i64 parse_int_arg(const std::map<std::string, std::string>& args,
                  const std::string& key, i64 low, i64 high);
std::string parse_text_arg(const std::map<std::string, std::string>& args,
                           const std::string& key,
                           std::initializer_list<std::string> allowed);
void ensure_keys(const std::map<std::string, std::string>& args,
                 std::initializer_list<std::string> allowed);
std::string lower_text(std::string value);

struct GameState {
    int width = 9;
    int wave = 1;
    int tick = 0;
    int score = 0;
    int ship_x = 4;
    int shields = 3;
    bool initialized = false;
    bool game_over = false;
};

struct Alien {
    int aid = 0;
    Kind kind = Kind::Scout;
    int x = 0;
    int hp = 0;
    int max_hp = 0;
    int points = 0;
    bool alive = true;
    bool damage(int amount);
};

Alien build_alien(int aid, Kind kind, int x, int hp);
std::string state_header(const GameState& state, int alive, int total);
std::string alien_line(const Alien& alien);

struct Registry {
    std::vector<Alien> items;
    int next_id = 1;
    void reset();
    void add(const Alien& alien);
    Alien* get(int aid);
    const Alien* get(int aid) const;
    std::vector<Alien> all_sorted() const;
    std::vector<Alien> alive_sorted() const;
    int count() const;
    int alive_count() const;
    int hp_total() const;
};

struct Frame {
    GameState state;
    std::vector<Alien> rows;
    int next_id = 1;
};

class JournalLog {
public:
    void reset(const Frame& frame);
    void capture(const Frame& frame);
    std::size_t depth() const;
    bool rollback(int steps, Frame& restored);
private:
    std::vector<Frame> frames_;
};

class OperationEngine {
public:
    OperationEngine();
    std::vector<std::string> initialize(int width, int shields);
    std::vector<std::string> spawn(Kind kind, int x, int hp);
    std::vector<std::string> move(int delta);
    std::vector<std::string> fire(int aid);
    std::vector<std::string> step(int count);
    std::vector<std::string> rollback(int steps);
    std::vector<std::string> report(const std::string& view,
                                    std::optional<std::string> kind,
                                    int limit);
private:
    Frame capture_frame() const;
    void commit();
    void restore(const Frame& frame);
    GameState state_;
    Registry registry_;
    JournalLog journal_;
};

std::vector<Alien> filter_roster(const std::vector<Alien>& rows,
                                const std::optional<std::string>& kind);
std::vector<Alien> top_aliens(const std::vector<Alien>& rows, int limit);
i64 mean_bp(i64 total, i64 count);
int median_int(std::vector<int> values);
std::string describe_stats(const std::vector<Alien>& rows,
                           const Registry& registry);
}
