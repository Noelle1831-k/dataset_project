#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> splitPath(const string& text, char separator) {
  vector<string> parts;
  if (text.empty()) return parts;
  size_t start = 0;
  while (true) {
    size_t marker = text.find(separator, start);
    if (marker == string::npos) {
      parts.push_back(text.substr(start));
      break;
    }
    parts.push_back(text.substr(start, marker - start));
    start = marker + 1;
  }
  return parts;
}

}  // namespace

namespace engine {

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {
  journal_.reset(registry_.snapshot());
}

Registry& OperationEngine::state() { return registry_; }

vector<string> OperationEngine::registerEntity(const Params& params) {
  string entity = params.get("entity");
  if (entity == "station") {
    Station station = buildStation(params);
    registry_.addStation(station);
    journal_.record(registry_.snapshot());
    return {"OK REGISTERED type=station id=" + station.id};
  }
  if (entity == "route") {
    Route route = buildRoute(params);
    if (registry_.station(route.from) == nullptr || registry_.station(route.to) == nullptr) {
      throw CliError(Status::NotFound);
    }
    registry_.addRoute(route);
    journal_.record(registry_.snapshot());
    return {"OK REGISTERED type=route id=" + route.id};
  }
  throw CliError(Status::BadArg);
}

vector<string> OperationEngine::update(const Params& params) {
  string routeId = params.get("id");
  const Route* current = registry_.route(routeId);
  if (current == nullptr) throw CliError(Status::NotFound);
  Route staged = *current;
  bool changed = false;
  if (params.has("minutes")) {
    staged.minutes = checkedInt(decodeInt(params, "minutes"), 1, 1440);
    changed = true;
  }
  if (params.has("traffic")) {
    staged.traffic = checkedInt(decodeInt(params, "traffic"), 0, 5000);
    changed = true;
  }
  if (params.has("status")) {
    staged.status = checkedStatus(params.get("status"));
    changed = true;
  }
  if (params.has("fare")) {
    staged.fare = checkedInt(decodeInt(params, "fare"), 0, 100000);
    changed = true;
  }
  if (params.has("distance")) {
    staged.distance = checkedInt(decodeInt(params, "distance"), 1, 100000);
    changed = true;
  }
  if (params.has("emission")) {
    staged.emission = checkedInt(decodeInt(params, "emission"), 0, 100000);
    changed = true;
  }
  if (!changed) throw CliError(Status::BadArg);
  registry_.replaceRoute(staged);
  journal_.record(registry_.snapshot());
  return {"OK UPDATED id=" + routeId};
}

vector<string> OperationEngine::remove(const Params& params) {
  string entityId = params.get("id");
  if (registry_.route(entityId) != nullptr) {
    registry_.removeRoute(entityId);
    journal_.record(registry_.snapshot());
    return {"OK REMOVED id=" + entityId + " cascaded=0"};
  }
  if (registry_.station(entityId) != nullptr) {
    vector<string> cascaded = registry_.removeStation(entityId);
    journal_.record(registry_.snapshot());
    return {"OK REMOVED id=" + entityId + " cascaded=" + to_string(cascaded.size())};
  }
  throw CliError(Status::NotFound);
}

vector<string> OperationEngine::plan(const Params& params) {
  string origin = params.get("from");
  string target = params.get("to");
  string preference = params.get("preference");
  if (preference != "fast" && preference != "cheap" && preference != "green") {
    throw CliError(Status::BadArg);
  }
  if (registry_.station(origin) == nullptr || registry_.station(target) == nullptr) {
    throw CliError(Status::NotFound);
  }
  if (origin == target) {
    return {"OK PLAN mode=" + preference + " cost=0 minutes=0 fare=0 hops=0 path=" + origin};
  }
  map<string, PathLabel> labels;
  labels[origin] = PathLabel{0, 0, 0, 0, 0, "", origin};
  unordered_set<string> settled;
  while (settled.size() < labels.size()) {
    string node;
    bool chosen = false;
    for (const auto& entry : labels) {
      if (settled.find(entry.first) != settled.end()) continue;
      if (!chosen || entry.second < labels[node]) {
        node = entry.first;
        chosen = true;
      }
    }
    if (!chosen || node == target) break;
    settled.insert(node);
    const PathLabel& base = labels[node];
    for (const Route& route : registry_.routesFrom(node)) {
      i64 effective = effectiveMinutes(route);
      i64 primary = get<0>(base);
      if (preference == "fast") primary += effective;
      else if (preference == "cheap") primary += route.fare;
      else primary += route.emission;
      string routePath = get<5>(base).empty() ? route.id : get<5>(base) + "/" + route.id;
      PathLabel candidate{
          primary, get<1>(base) + effective, get<2>(base) + route.fare,
          get<3>(base) + route.emission, get<4>(base) + 1, routePath,
          get<6>(base) + "|" + route.to};
      auto known = labels.find(route.to);
      if (known == labels.end() || candidate < known->second) labels[route.to] = candidate;
    }
  }
  auto found = labels.find(target);
  if (found == labels.end()) throw CliError(Status::NoRoute);
  const PathLabel& final = found->second;
  vector<string> routeIds = splitPath(get<5>(final), '/');
  vector<string> stations = splitPath(get<6>(final), '|');
  string tokenPath = stations.empty() ? origin : stations[0];
  for (size_t index = 0; index < routeIds.size(); ++index) {
    tokenPath += "|" + routeIds[index] + "|" + stations[index + 1];
  }
  return {"OK PLAN mode=" + preference + " cost=" + to_string(get<0>(final)) +
          " minutes=" + to_string(get<1>(final)) + " fare=" + to_string(get<2>(final)) +
          " hops=" + to_string(get<4>(final)) + " path=" + tokenPath};
}

vector<string> OperationEngine::rollback(const Params& params) {
  i64 steps = checkedInt(decodeInt(params, "steps"), 1, 200);
  registry_.restore(journal_.rollback(steps));
  return {"OK ROLLBACK steps=" + to_string(steps)};
}

}  // namespace engine
