#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Fields = std::map<std::string, std::string>;

enum class Status {
    Ok = 0,
    BadCmd,
    BadArg,
    BadId,
    BadKey,
    BadRange,
    BadType,
    BadColor,
    Duplicate,
    NotFound,
    Limit,
    Empty,
};

const char *statusCode(Status status);

struct Stop {
    i64 pos;
    i64 r;
    i64 g;
    i64 b;
    i64 alpha;
};

class Gradient {
 public:
    std::string id;
    std::string type;
    i64 angle;
    i64 opacity;
    std::vector<Stop> stops;

    Gradient();
    Gradient(std::string gid, std::string gtype, i64 degrees);

    Stop *find(i64 pos);
    const Stop *find(i64 pos) const;
    bool putStop(const Stop &stop);
    bool dropStop(i64 pos);
    std::string describe() const;
};

std::string formatColor(const i64 rgb[3]);

void splitLine(const std::string &line, std::string &keyword, std::vector<std::string> &tokens);
Status parseFields(const std::vector<std::string> &tokens,
                   const std::vector<std::string> &allowed,
                   Fields &fields);
bool hasKey(const Fields &fields, const std::string &key);
Status requireKeys(const Fields &fields, const std::vector<std::string> &names);
Status parseIntField(const Fields &fields, const std::string &key, i64 low, i64 high, i64 &value);
Status parseId(const Fields &fields, std::string &value, const std::string &key = "id");
Status parseColor(const Fields &fields, i64 rgb[3], const std::string &key = "color");
Status parseType(const Fields &fields, std::string &value, const std::string &key = "type");

class Registry {
 public:
    bool add(const Gradient &gradient);
    Gradient *get(const std::string &gid);
    const Gradient *get(const std::string &gid) const;
    bool remove(const std::string &gid);
    std::vector<Gradient> all() const;
    std::size_t count() const;
    i64 stopTotal() const;

 private:
    std::unordered_map<std::string, Gradient> items_;
};

class Journal {
 public:
    explicit Journal(Registry &registry);

    void record();
    i64 rollback(i64 steps);
    std::size_t depth() const;

 private:
    Registry &registry_;
    std::deque<Registry> snapshots_;
};

struct Query {
    std::string type;
    i64 minStops;
    i64 maxStops;
    i64 minAngle;
    i64 maxAngle;
    std::string sort;
    i64 limit;
    std::string mode;
};

const std::vector<std::string> &filterKeys();
Status parseQuery(const Fields &fields, Query &query);
bool matches(const Gradient &gradient, const Query &query);
std::vector<Gradient> applyFilter(const Registry &registry, const Query &query);

i64 mean(const std::vector<i64> &values);
i64 median(const std::vector<i64> &values);
i64 percentile(const std::vector<i64> &values, i64 pct);
std::string renderRows(const std::vector<Gradient> &rows);
std::string renderStats(const std::vector<Gradient> &rows);

class Engine {
 public:
    Engine(Registry &registry, Journal &journal);

    Status define(const Fields &fields, std::string &out);
    Status stop(const Fields &fields, std::string &out);
    Status update(const Fields &fields, std::string &out);
    Status remove(const Fields &fields, std::string &out);
    Status sample(const Fields &fields, std::string &out);
    Status rollback(const Fields &fields, std::string &out);

 private:
    Registry &registry_;
    Journal &journal_;
};

}  // namespace engine

#endif  // ENGINE_COMMON_HPP
