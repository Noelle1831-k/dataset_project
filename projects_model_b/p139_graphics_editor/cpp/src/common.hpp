#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 HASH_MOD = 1000000007;
constexpr i64 MAX_DIM = 4096;
constexpr i64 MAX_TEXT = 200;
constexpr i64 MAX_SHAPES = 100;

enum class Status { Ok, BadArg, NotFound, Empty, Limit, StateError };

struct Image {
    std::string id;
    i64 width = 0;
    i64 height = 0;
    i64 bg = 0;
    i64 bright = 0;
    i64 contrast = 0;
    i64 rotation = 0;
    std::string filterName = "NONE";
    i64 texts = 0;
    i64 textlen = 0;
    i64 shapes = 0;
    i64 area = 0;
    i64 revision = 0;
    i64 checksum = 0;
    bool active = true;
};

struct FilterTerm {
    std::string field;
    std::string op;
    std::string text;
    i64 number = 0;
    bool numeric = false;
};

struct QuerySpec {
    std::vector<FilterTerm> terms;
    std::string sortField = "id";
    bool descending = false;
    i64 limit = 100;
    bool valid = true;
    std::string error;
};

std::vector<std::string> tokenize(const std::string& line);
bool parseInteger(const std::string& token, i64& value);
bool validId(const std::string& token);
std::string upperText(const std::string& token);
bool splitFilter(const std::string& token, std::string& field,
                 std::string& op, std::string& value);

bool inRange(i64 value, i64 low, i64 high);
bool validFilter(const std::string& name);
bool validShape(const std::string& kind);
i64 filterCode(const std::string& name);
i64 editCode(const std::string& operation);
i64 checksumSeed(i64 width, i64 height, i64 background);
Image newImage(const std::string& id, i64 width, i64 height, i64 background);
Image cloneImage(const Image& image);
i64 ink(const Image& image);
void stamp(Image& image, const std::string& operation, i64 first = 0,
           i64 second = 0);
std::string stateName(const Image& image);

class Registry {
public:
    bool contains(const std::string& id) const;
    bool create(const Image& image);
    const Image* get(const std::string& id) const;
    Image* getMutable(const std::string& id);
    void replace(const Image& image);
    std::vector<Image> allItems() const;
    std::vector<Image> activeItems() const;
    i64 totalCount() const;
    i64 activeCount() const;
    i64 removedCount() const;
    std::map<std::string, i64> filterCounts() const;

private:
    std::unordered_map<std::string, Image> items_;
};

class JournalLog {
public:
    void record(const Image& image);
    i64 depth(const std::string& id) const;
    void clear(const std::string& id);
    std::string rewind(Registry& registry, const std::string& id, i64 steps);

private:
    std::unordered_map<std::string, std::vector<Image>> history_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    std::string create(const std::vector<std::string>& tokens);
    std::string edit(const std::vector<std::string>& tokens);
    std::string remove(const std::vector<std::string>& tokens);
    std::string undo(const std::vector<std::string>& tokens);

private:
    std::string finish(Image& image, const std::string& operation,
                       i64 first = 0, i64 second = 0);
    std::string crop(Image& image, const std::vector<std::string>& tokens);
    std::string resize(Image& image, const std::vector<std::string>& tokens);
    std::string rotate(Image& image, const std::vector<std::string>& tokens);
    std::string tone(Image& image, const std::vector<std::string>& tokens,
                     const std::string& operation);
    std::string filter(Image& image, const std::vector<std::string>& tokens);
    std::string text(Image& image, const std::vector<std::string>& tokens);
    std::string shape(Image& image, const std::vector<std::string>& tokens);
    Registry& registry_;
    JournalLog& journal_;
};

i64 metricValue(const Image& image, const std::string& field);
std::string renderRow(const Image& image);
bool intFieldValue(const Image& image, const std::string& field, i64& value);

class MetricsCalculator {
public:
    explicit MetricsCalculator(const Registry& registry);
    std::string inspect(const Image& image) const;
    std::string stats() const;

private:
    const Registry& registry_;
};

QuerySpec parseQuery(const std::vector<std::string>& tokens);
std::string findImages(const Registry& registry,
                       const std::vector<std::string>& tokens);
std::string rankImages(const Registry& registry,
                       const std::vector<std::string>& tokens);

}  // namespace engine
