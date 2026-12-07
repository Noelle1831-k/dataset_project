#ifndef TRAFFIC_COMMON_HPP
#define TRAFFIC_COMMON_HPP
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty };
enum class Mode { Fastest, Shortest, Balanced };
const i64 CAPACITY_PER_LANE = 1800;
const i64 MAX_CONGESTION_BPS = 20000;
const i64 ALERT_BPS = 7500;

struct Road {
    std::string id, source, target;
    i64 distance = 0, base = 0, lanes = 0, flow = 0, accidents = 0;
    bool closed = false;
};
struct Counts { i64 total = 0, open = 0, closed = 0; };
struct KeyValues { std::unordered_map<std::string, std::string> data; };

std::vector<std::string> lexSplit(const std::string &line);
std::string lexUpper(std::string text);
void lexParseKv(const std::vector<std::string> &args,
                std::initializer_list<const char *> allowed, KeyValues &out);
std::string lexGet(const KeyValues &kv, const std::string &key);
std::string lexDecodeId(const std::string &text);
i64 lexDecodeInt(const std::string &text, i64 low, i64 high);
Mode lexDecodeMode(const std::string &text);
std::string modeName(Mode mode);

Road domBuild(const std::string &id, const std::string &from, const std::string &to,
              i64 distance, i64 base, i64 lanes);
i64 domCapacity(const Road &road);
i64 domCongestion(const Road &road);
i64 domMinutes(const Road &road);
std::string domStatus(const Road &road);
std::string domAlert(const Road &road);

class Registry {
public:
    void add(const Road &road);
    Road &get(const std::string &id);
    void remove(const std::string &id);
    std::vector<Road> ordered() const;
    std::map<std::string, Road> snapshot() const;
    void restore(const std::map<std::string, Road> &state);
    Counts counts() const;
    const std::unordered_map<std::string, Road> &all() const { return roads_; }
private:
    std::unordered_map<std::string, Road> roads_;
};

class Journal {
public:
    void remember(const Registry &registry);
    void discard();
    std::vector<std::string> rollback(Registry &registry, i64 steps);
private:
    std::vector<std::map<std::string, Road>> stack_;
};

std::vector<std::string> opsRegister(Registry &registry, const std::vector<std::string> &args);
std::vector<std::string> opsUpdate(Registry &registry, const std::vector<std::string> &args);
std::vector<std::string> opsRemove(Registry &registry, const std::vector<std::string> &args);
std::vector<std::string> opsRoute(Registry &registry, const std::vector<std::string> &args);
i64 opsEdgeCost(const Road &road, Mode mode);
std::vector<std::string> srchFilter(Registry &registry, const std::vector<std::string> &args);
std::vector<Road> srchTop(Registry &registry, i64 limit);
std::string srchRenderTop(Registry &registry, i64 limit);
i64 metMean(const std::vector<i64> &values);
i64 metMedian(std::vector<i64> values);
i64 metPercentile(std::vector<i64> values, i64 percent);
std::vector<std::string> metReport(Registry &registry);
}
#endif
