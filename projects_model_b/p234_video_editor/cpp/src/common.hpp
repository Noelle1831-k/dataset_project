#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

inline const std::vector<std::string> KINDS = {"video", "audio", "image", "text"};
inline const std::vector<std::string> TRACKS = {"v1", "v2", "a1", "a2"};
inline const std::vector<std::string> EFFECTS = {"none", "blur", "sepia", "sharpen"};
inline constexpr int MAX_ASSETS = 128;
inline constexpr int MAX_CLIPS = 512;
inline constexpr int MAX_HISTORY = 512;
inline constexpr i64 MAX_TIME = 3600000;

enum class Status { Ok, BadArg, NotFound, Empty };

struct ProtocolError {
    std::string code;
    explicit ProtocolError(std::string value) : code(std::move(value)) {}
};

struct Asset {
    std::string ident;
    std::string kind;
    i64 duration = 0;
};

struct Clip {
    std::string ident;
    std::string asset;
    std::string track;
    std::string effect = "none";
    i64 start = 0;
    i64 in = 0;
    i64 out = 0;
    int strength = 0;
    i64 gain = 0;
    i64 duration() const { return out - in; }
};

struct Registry {
    std::unordered_map<std::string, Asset> assets;
    std::unordered_map<std::string, Clip> clips;
    std::vector<std::string> order;
    i64 next_clip = 1;

    int assetCount() const;
    int clipCount() const;
    void addAsset(const Asset &asset);
    const Asset &getAsset(const std::string &ident) const;
    Clip addClip(const Asset &asset, const std::string &track, i64 start,
                 i64 in, i64 out, const std::string &effect, int strength, i64 gain);
    const Clip &getClip(const std::string &ident) const;
    void replaceClip(const Clip &clip);
    void removeClip(const std::string &ident);
};

class Journal {
  public:
    Journal();
    bool canRecord() const;
    void record(const Registry &registry);
    Registry restore(i64 target);
    int version() const;

  private:
    std::vector<Registry> snapshots_;
};

using Values = std::unordered_map<std::string, std::string>;
std::vector<std::string> tokenize(const std::string &raw);
i64 parseInteger(const std::string &text);
Values parseKv(const std::vector<std::string> &tokens,
               const std::vector<std::string> &allowed,
               const std::vector<std::string> &required);
i64 intField(const Values &values, const std::string &key,
             std::optional<i64> fallback = std::nullopt,
             std::optional<i64> low = std::nullopt,
             std::optional<i64> high = std::nullopt);
bool validId(const std::string &text);
std::string requireId(const std::string &text);

std::string defaultTrack(const std::string &kind);
bool trackForKind(const std::string &kind, const std::string &track);
void checkAsset(const std::string &kind, i64 duration);
void checkTrim(const Asset &asset, i64 in, i64 out, i64 start);
void checkEffect(const std::string &effect, int strength);
void checkGain(i64 gain);
Asset makeAsset(const std::string &ident, const std::string &kind, i64 duration);
Clip makeClip(const std::string &ident, const Asset &asset,
              const std::string &track, i64 start, i64 in, i64 out,
              const std::string &effect, int strength, i64 gain);

std::vector<const Clip *> selectClips(const Registry &registry,
                                     const Values &values);
std::string renderClip(const Registry &registry, const Clip &clip);
std::vector<std::string> runFilter(const Registry &registry,
                                   const std::vector<std::string> &tokens);

std::vector<std::string> runReport(const Registry &registry,
                                   const std::vector<std::string> &tokens);

class OperationEngine {
  public:
    std::vector<std::string> handleImport(const std::vector<std::string> &tokens);
    std::vector<std::string> handlePlace(const std::vector<std::string> &tokens);
    std::vector<std::string> handleModify(const std::vector<std::string> &tokens);
    std::vector<std::string> handleRemove(const std::vector<std::string> &tokens);
    std::vector<std::string> handleRollback(const std::vector<std::string> &tokens);
    std::vector<std::string> handleFilter(const std::vector<std::string> &tokens);
    std::vector<std::string> handleReport(const std::vector<std::string> &tokens);

  private:
    void gate();
    Registry registry_;
    Journal journal_;
};
}  // namespace engine
