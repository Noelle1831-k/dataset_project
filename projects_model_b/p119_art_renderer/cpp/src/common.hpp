#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok = 0, Args, Id, Range, Dup, NotFound, State, Empty, Syntax, Cmd };

const i64 kIntensityMax = 1000;
const i64 kDefaultIntensity = 500;
const i64 kPaletteMod = 16;
const i64 kDimMax = 4096;
const i64 kStrokeMax = 100000;
const i64 kRankMax = 50;
const i64 kScoreCap = 10000;
const i64 kBonusCap = 2000;
const i64 kIdMax = 16;

struct Layer {
    std::string id;
    i64 cols = 0;
    i64 rows = 0;
    i64 palette = 0;
    i64 strokes = 0;
    i64 intensity = kDefaultIntensity;
    i64 filterCount = 0;
    i64 filterTotal = 0;
    i64 seq = 0;
    bool live = true;
};

struct Registry {
    std::unordered_map<std::string, Layer> layers;
    i64 seq = 0;
};

struct Undo {
    std::string kind;
    std::string id;
    i64 a = -1;
    i64 b = -1;
    i64 c = -1;
    i64 d = -1;
    i64 e = -1;
};

struct Journal {
    std::vector<Undo> entries;
};

const char *statusCode(Status status);
bool isLive(const Layer &layer);

namespace lex {
std::vector<std::string> split(const std::string &line);
std::string upper(std::string value);
bool parseInt(const std::string &token, i64 low, i64 high, i64 &out);
bool resolveId(const std::string &token, std::string &out);
bool resolveKind(const std::string &token, std::string &out);
}  // namespace lex

namespace dom {
Layer makeLayer(const std::string &id, i64 cols, i64 rows, i64 palette, i64 seq);
i64 density(const Layer &layer);
void applyFilter(const Layer &layer, const std::string &kind, i64 amount,
                 i64 &intensity, i64 &palette, i64 &filterTotal);
}  // namespace dom

namespace reg {
Layer *find(Registry &registry, const std::string &id);
bool add(Registry &registry, const Layer &layer);
bool drop(Registry &registry, const std::string &id);
i64 count(const Registry &registry);
i64 liveCount(const Registry &registry);
}  // namespace reg

namespace jrn {
void record(Journal &journal, const std::string &kind, const std::string &id, const Layer *prev);
i64 depth(const Journal &journal);
Status rollback(Registry &registry, Journal &journal, i64 steps, i64 &undone);
}  // namespace jrn

namespace met {
i64 score(const Layer &layer);
void aggregate(const std::vector<i64> &values, i64 &mean, i64 &median);
std::string layerLine(const Layer &layer);
std::string rankLine(i64 position, const Layer &layer, i64 value);
std::string rankFooter(i64 count, i64 mean, i64 median);
std::string packetLine(const std::string &id, i64 strokes, i64 intensity);
}  // namespace met

namespace srch {
void renderRank(Registry &registry, i64 limit, std::vector<std::string> &lines);
}  // namespace srch

namespace ops {
Status create(Registry &registry, Journal &journal, const std::vector<std::string> &args,
              std::vector<std::string> &lines);
Status stroke(Registry &registry, Journal &journal, const std::vector<std::string> &args,
              std::vector<std::string> &lines);
Status filter(Registry &registry, Journal &journal, const std::vector<std::string> &args,
              std::vector<std::string> &lines);
Status remove(Registry &registry, Journal &journal, const std::vector<std::string> &args,
              std::vector<std::string> &lines);
Status rollback(Registry &registry, Journal &journal, const std::vector<std::string> &args,
                std::vector<std::string> &lines);
}  // namespace ops
}  // namespace engine

#endif
