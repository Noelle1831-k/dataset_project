#pragma once
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
  Ok, Syntax, BadArg, Duplicate, NotFound, Empty, NoRoute, Unknown
};

std::string statusCode(Status status);

class CliError : public std::exception {
 public:
  explicit CliError(Status status);
  Status status() const;
  const char* what() const noexcept override;

 private:
  Status status_;
  std::string message_;
};

struct Params {
  std::unordered_map<std::string, std::string> values;
  bool has(const std::string& key) const;
  std::string get(const std::string& key, const std::string& fallback = "") const;
};

struct LexResult {
  bool hasCommand = false;
  std::string command;
  Params params;
};

struct Station {
  std::string id;
  i64 zone = 0;
  i64 hub = 0;
};

struct Route {
  std::string id;
  std::string from;
  std::string to;
  std::string mode;
  i64 minutes = 0;
  i64 distance = 0;
  i64 fare = 0;
  i64 emission = 0;
  i64 traffic = 0;
  std::string status = "open";
};

struct Snapshot {
  std::unordered_map<std::string, Station> stations;
  std::unordered_map<std::string, Route> routes;
};

using PathLabel = std::tuple<i64, i64, i64, i64, i64, std::string, std::string>;

LexResult parseLine(const std::string& line);
void ensureKeys(const Params& params, const std::vector<std::string>& allowed);
std::string requireText(const Params& params, const std::string& key);
i64 decodeInt(const Params& params, const std::string& key,
              bool required = true, i64 fallback = 0);

bool validId(const std::string& value);
i64 checkedInt(i64 value, i64 low, i64 high);
std::string checkedMode(const std::string& value);
std::string checkedStatus(const std::string& value);
Station buildStation(const Params& fields);
Route buildRoute(const Params& fields);
i64 effectiveMinutes(const Route& route);

class Registry {
 public:
  bool hasAny(const std::string& entityId) const;
  void addStation(const Station& station);
  void addRoute(const Route& route);
  void replaceRoute(const Route& route);
  const Station* station(const std::string& stationId) const;
  const Route* route(const std::string& routeId) const;
  void removeRoute(const std::string& routeId);
  std::vector<std::string> removeStation(const std::string& stationId);
  std::vector<Station> allStations() const;
  std::vector<Route> allRoutes() const;
  std::vector<Route> routesFrom(const std::string& stationId) const;
  Snapshot snapshot() const;
  void restore(const Snapshot& state);

 private:
  std::unordered_map<std::string, Station> stations_;
  std::unordered_map<std::string, Route> routes_;
};

class JournalLog {
 public:
  void reset(const Snapshot& state);
  void record(const Snapshot& state);
  i64 depth() const;
  Snapshot rollback(i64 steps);

 private:
  std::vector<Snapshot> states_;
};

class OperationEngine {
 public:
  OperationEngine(Registry& registry, JournalLog& journal);
  std::vector<std::string> registerEntity(const Params& params);
  std::vector<std::string> update(const Params& params);
  std::vector<std::string> remove(const Params& params);
  std::vector<std::string> plan(const Params& params);
  std::vector<std::string> rollback(const Params& params);
  Registry& state();

 private:
  Registry& registry_;
  JournalLog& journal_;
};

struct RouteQuery {
  bool hasId = false;
  bool hasMode = false;
  bool hasStatus = false;
  bool hasOrigin = false;
  bool hasTarget = false;
  std::string id;
  std::string mode;
  std::string status;
  std::string origin;
  std::string target;
  i64 minMinutes = 1;
  i64 maxMinutes = 1440;
  i64 minFare = 0;
  i64 maxFare = 100000;
  std::string sortKey = "id";
  std::string order = "asc";
  i64 limit = 100;
  explicit RouteQuery(const Params& fields);
};

bool routeMatches(const Route& route, const RouteQuery& query);
std::vector<Route> selectRoutes(const std::vector<Route>& routes, const RouteQuery& query);

struct ReportStats {
  i64 routes = 0;
  i64 stations = 0;
  i64 avg = 0;
  i64 median = 0;
  i64 p90 = 0;
  i64 fare = 0;
  i64 distance = 0;
  i64 emission = 0;
};

ReportStats summarize(i64 stationCount, const std::vector<Route>& routes);
std::string formatReport(const ReportStats& stats);
std::string formatRoute(const Route& route);
std::vector<std::string> formatFilter(const std::vector<Route>& routes);

}  // namespace engine
