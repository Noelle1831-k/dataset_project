#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

inline constexpr i64 MIN_DURATION_MS = 100;
inline constexpr i64 MAX_DURATION_MS = 60000;
inline constexpr i64 MIN_MOTION = 0;
inline constexpr i64 MAX_MOTION = 1000;
inline constexpr i64 MIN_GRID = 1;
inline constexpr i64 MAX_GRID = 12;
inline constexpr i64 MAX_CELLS = 144;
inline constexpr i64 MAX_CLIPS = 200;
inline constexpr i64 MIN_SPEED_BP = 100;
inline constexpr i64 MAX_SPEED_BP = 40000;
inline constexpr i64 SPEED_UNIT = 10000;
inline const std::string TAG_ANY = "*";

struct Clip {
    std::string id;
    i64 durationMs = 0;
    i64 motion = 0;
    std::string tag;
};

struct Snapshot {
    std::map<std::string, Clip> clips;
    i64 rows = 1;
    i64 cols = 1;
    std::map<i64, std::string> cells;
};

struct Effect {
    i64 cell = 0;
    Clip clip;
    i64 eff = 0;
};

struct RenderStats {
    i64 filled = 0;
    i64 capacity = 0;
    i64 loopMs = 0;
    i64 totalMs = 0;
    i64 meanMs = 0;
    i64 medianMs = 0;
    i64 p90Ms = 0;
    i64 outliers = 0;
    i64 utilBp = 0;
};

class Registry {
  public:
    std::map<std::string, Clip> clips;
    i64 rows = 1;
    i64 cols = 1;
    std::map<i64, std::string> cells;

    i64 capacity() const;
    i64 clipCount() const;
    i64 cellCount() const;
    bool hasClip(const std::string &clipId) const;
    const Clip *findClip(const std::string &clipId) const;
    void addClip(const Clip &clip);
    i64 cellOf(const std::string &clipId) const;
    bool dropClip(const std::string &clipId);
    i64 place(i64 index, const std::string &clipId);
    i64 resize(i64 newRows, i64 newCols);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

class Journal {
  public:
    std::vector<Snapshot> entries;

    void record(const Snapshot &snap);
    i64 depth() const;
    bool isEmpty() const;
    bool rollback(i64 steps, Snapshot &out);
};

struct OperationEngine {
    Registry *registry = nullptr;
    Journal *journal = nullptr;

    std::vector<std::string> registerClip(const std::vector<std::string> &args);
    std::vector<std::string> removeClip(const std::vector<std::string> &args);
    std::vector<std::string> setGrid(const std::vector<std::string> &args);
    std::vector<std::string> layer(const std::vector<std::string> &args);
    std::vector<std::string> filter(const std::vector<std::string> &args);
    std::vector<std::string> render(const std::vector<std::string> &args);
    std::vector<std::string> rollback(const std::vector<std::string> &args);
};

std::vector<std::string> tokenize(const std::string &line);
bool isDecimal(const std::string &token);
bool decodeInt(const std::string &token, i64 &out);
bool inRange(i64 value, i64 low, i64 high);
bool decodeClipId(const std::string &token, std::string &out);
bool decodeTag(const std::string &token, std::string &out);
std::string decodeCommand(const std::string &token, bool &known);

Clip makeClip(const std::string &clipId, i64 durationMs, i64 motion, const std::string &tag);
i64 capacity(i64 rows, i64 cols);
i64 effectiveMs(i64 durationMs, i64 speedBp);
i64 average(i64 total, i64 count);
std::string motionBand(i64 motion);
bool fitsGrid(i64 rows, i64 cols);

bool matches(const Clip &clip, i64 minMotion, const std::string &tag);
bool clipLess(const Clip &left, const Clip &right);
std::vector<Clip> filterClips(const std::map<std::string, Clip> &clips, i64 minMotion,
                              const std::string &tag);
std::vector<Effect> cellEffects(const Registry &registry, i64 speedBp);
std::vector<Effect> topRows(const std::vector<Effect> &effects, i64 limit);

i64 medianMs(const std::vector<i64> &values);
i64 percentileMs(const std::vector<i64> &values, i64 percent);
i64 outlierCount(const std::vector<i64> &values, i64 medianValue);
RenderStats summarize(const std::vector<Effect> &effects, i64 capacityValue);
std::string formatFilter(i64 minMotion, const std::string &tag, i64 matched);
std::string formatMatch(const Clip &clip, i64 cell);
std::string formatRender(const RenderStats &stats, i64 speedBp);
std::string formatTop(i64 rank, const Effect &row);

std::vector<std::string> route(OperationEngine &engine, const std::string &line, bool &stop);

} // namespace engine

#endif
