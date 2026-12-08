#ifndef P386_COMMON_HPP
#define P386_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <map>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

inline const std::map<std::string, int> STYLE_BONUS = {
    {"dots", 12}, {"stripes", 25}, {"grid", 18}, {"waves", 30}, {"chevron", 22}};
inline const std::vector<std::string> SHAPE_KINDS = {
    "circle", "square", "triangle", "star"};

enum class Status { Ok, BadArg, NotFound, Empty };
enum class StatusCode { Ok, BadInt, Range };

struct Pattern {
    std::string style;
    int scale;
    int opacity;
    std::string color;
};

struct Shape {
    std::string kind;
    int x;
    int y;
    int size;
};

struct Canvas {
    std::string id;
    int width = 0;
    int height = 0;
    int tone = 0;
    std::optional<Pattern> pattern;
    std::vector<Shape> shapes;
};

struct RegistryState {
    std::vector<std::string> order;
    std::unordered_map<std::string, Canvas> items;
};

std::vector<std::string> splitLine(const std::string &line);
bool decodeId(const std::string &token, std::string &out);
bool decodeStyle(const std::string &token, std::string &out);
bool decodeShape(const std::string &token, std::string &out);
bool decodeColor(const std::string &token, std::string &out);
StatusCode parseNumber(const std::string &token, int low, int high, int &out);

Canvas createCanvas(const std::string &id, int width, int height, int tone);
i64 colorLuma(const std::string &color);
i64 canvasScore(const Canvas &canvas);
std::string patternName(const Canvas &canvas);
bool hasPattern(const Canvas &canvas);

class Registry {
public:
    bool add(const Canvas &canvas);
    Canvas *get(const std::string &id);
    const Canvas *get(const std::string &id) const;
    std::vector<Canvas> all() const;
    int count() const;
    int patternedCount() const;
    RegistryState snapshot() const;
    void restore(const RegistryState &state);

private:
    std::unordered_map<std::string, Canvas> items_;
    std::vector<std::string> order_;
};

class JournalLog {
public:
    explicit JournalLog(int capacity = 2500);
    void record(const Registry &registry);
    int depth() const;
    int rollback(Registry &registry, int steps);

private:
    std::vector<RegistryState> stack_;
    int capacity_;
};

std::vector<Canvas> orderCanvases(std::vector<Canvas> canvases);
std::vector<Canvas> filterByTone(const std::vector<Canvas> &canvases, int low, int high);
std::vector<Canvas> leaderboard(const std::vector<Canvas> &canvases, int limit);
bool matchesStyle(const Canvas &canvas, const std::string &style);

i64 averageScore(const std::vector<Canvas> &canvases);
std::vector<std::string> formatFilter(const std::vector<Canvas> &canvases);
std::vector<std::string> formatReport(const Registry &registry);

struct Response {
    std::vector<std::string> lines;
    bool stop = false;
};

class OperationEngine {
public:
    Response handle(const std::vector<std::string> &parts);

private:
    Response create(const std::vector<std::string> &parts);
    Response attachPattern(const std::vector<std::string> &parts);
    Response addShape(const std::vector<std::string> &parts);
    Response scan(const std::vector<std::string> &parts);
    Response inspect(const std::vector<std::string> &parts);
    Response rollback(const std::vector<std::string> &parts);
    Response report(const std::vector<std::string> &parts);

    Registry registry_;
    JournalLog journal_;
};

Response fail(const std::string &code);
Response pass(const std::vector<std::string> &lines);
} // namespace engine

#endif
