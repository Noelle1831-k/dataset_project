#ifndef TEXTURE_COMMON_HPP
#define TEXTURE_COMMON_HPP
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Exists, Range, Mode, State, Syntax, Unknown, Internal };

struct ProtocolError {
    Status code;
};

const char* statusName(Status code);

enum class Cmd { Create, Brush, Noise, Blend, Rollback, Report, Leaderboard, Exit, Quit };

struct Command {
    Cmd kind;
    std::vector<std::string> args;
};

int arity(Cmd kind);
Command tokenize(const std::string& line);
std::string decodeId(const std::string& text);
i64 toInt(const std::string& text, i64 low, i64 high);

i64 hash32(int x, int y, i64 seed, int salt);
int clamp8(i64 value);

struct Texture {
    std::string ident;
    int width = 0;
    int height = 0;
    i64 seed = 0;
    std::vector<int> grid;
    int revision = 0;
    int pixel(int x, int y) const { return grid[static_cast<std::size_t>(y * width + x)]; }
    void store(int x, int y, int value) { grid[static_cast<std::size_t>(y * width + x)] = value; }
};

Texture createTexture(const std::string& ident, int width, int height, i64 seed);
i64 checksum(const Texture& texture);
i64 edgeError(const Texture& texture);

struct Registry {
    std::unordered_map<std::string, Texture> items;
    int created = 0;
    bool add(Texture texture);
    bool has(const std::string& ident) const;
    Texture* get(const std::string& ident);
    std::vector<Texture*> all();
};

struct JournalLog {
    std::unordered_map<std::string, std::vector<std::vector<int>>> history;
    std::vector<std::string> events;
    void record(const Texture& texture, const std::string& action);
    int depth(const Texture& texture) const;
    void restore(Texture& texture, int steps);
    std::size_t traceSize() const;
};

class OperationEngine {
public:
    Registry* registry;
    JournalLog* journal;
    OperationEngine(Registry* reg, JournalLog* log);
    std::vector<std::string> create(const std::vector<std::string>& args);
    std::vector<std::string> brush(const std::vector<std::string>& args);
    std::vector<std::string> noise(const std::vector<std::string>& args);
    std::vector<std::string> blend(const std::vector<std::string>& args);
    std::vector<std::string> rollback(const std::vector<std::string>& args);
};

struct LeaderRow {
    i64 value = 0;
    std::string ident;
};

std::vector<int> histogram(const Texture& texture);
i64 metricValue(const Texture& texture, const std::string& metric);
std::string parseMetric(const std::string& text);
std::vector<LeaderRow> leaderboard(std::vector<Texture*> textures, const std::string& metric, int limit);

struct ReportData {
    int count = 0;
    i64 total = 0;
    int minimum = 0;
    int maximum = 0;
    i64 meanBp = 0;
    int median = 0;
    int p90 = 0;
    i64 edge = 0;
    i64 checksum = 0;
    std::vector<int> bands;
};

ReportData statistics(const Texture& texture);
std::vector<std::string> reportLines(const Texture& texture, int historyDepth);
std::vector<std::string> leaderboardLines(std::vector<Texture*> textures, const std::string& metric, int limit);
} // namespace engine
#endif
