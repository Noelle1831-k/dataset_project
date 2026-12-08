#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Args = std::unordered_map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Duplicate, Empty, Syntax };

struct EngineError {
    Status status;
};

struct Track {
    std::string id;
    std::string style;
    int bars;
    std::vector<i64> values;
};

struct Registry {
    std::unordered_map<std::string, Track> tracks;
    std::vector<std::string> order;
    bool add(const Track& track);
    Track* find(const std::string& id);
    const Track* find(const std::string& id) const;
    std::vector<std::string> all_ids() const;
    std::size_t count() const;
};

struct Journal {
    std::unordered_map<std::string, std::deque<std::pair<int, i64>>> undo;
    void record(const std::string& id, int bar, i64 old_value);
    bool has_undo(const std::string& id) const;
    bool pop(const std::string& id, int& bar, i64& old_value);
    void clear(const std::string& id);
};

bool lex_is_track_id(const std::string& value);
bool lex_parse_int(const std::string& text, i64 low, i64 high, i64& out, Status& status);
bool lex_decode(const std::vector<std::string>& tokens,
                const std::vector<std::string>& allowed,
                const std::vector<std::string>& required,
                Args& out, Status& status);

bool dom_valid_style(const std::string& style);
std::vector<i64> dom_initial_values(i64 base_bpm, int bars);
Track dom_create_track(const std::string& id, i64 base_bpm, int bars,
                       const std::string& style);

struct Stats {
    int n;
    i64 min_value;
    i64 max_value;
    i64 mean_x100;
    i64 median_x2;
    i64 variance_x100;
    i64 peak;
};

Stats met_compute(const Track& track);
std::string met_format_report(const Track& track, const Stats& stats);
std::string met_render_spark(const Track& track, const std::string& mode, int width);

bool srch_filter(Registry& registry, i64 minimum, i64 maximum,
                 const std::string& style, std::string& output);
bool srch_leaderboard(Registry& registry, const std::string& metric, i64 limit,
                      std::string& output);

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    bool load(const Args& args, std::string& output, Status& status);
    bool set_tempo(const Args& args, std::string& output, Status& status);
    bool rollback(const Args& args, std::string& output, Status& status);
private:
    Registry& registry_;
    Journal& journal_;
};

std::string status_code(Status status);

class CliApp {
public:
    CliApp();
    int run();
private:
    Registry registry_;
    Journal journal_;
    OperationEngine engine_;
    bool dispatch(const std::string& command, const std::vector<std::string>& argv,
                  std::string& output, bool& stop, Status& status);
};
}

#endif
