#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::hasAny(const string& entityId) const {
  return stations_.find(entityId) != stations_.end() ||
         routes_.find(entityId) != routes_.end();
}

void Registry::addStation(const Station& station) {
  if (hasAny(station.id)) throw CliError(Status::Duplicate);
  stations_[station.id] = station;
}

void Registry::addRoute(const Route& route) {
  if (hasAny(route.id)) throw CliError(Status::Duplicate);
  routes_[route.id] = route;
}

void Registry::replaceRoute(const Route& route) {
  routes_[route.id] = route;
}

const Station* Registry::station(const string& stationId) const {
  auto found = stations_.find(stationId);
  return found == stations_.end() ? nullptr : &found->second;
}

const Route* Registry::route(const string& routeId) const {
  auto found = routes_.find(routeId);
  return found == routes_.end() ? nullptr : &found->second;
}

void Registry::removeRoute(const string& routeId) {
  routes_.erase(routeId);
}

vector<string> Registry::removeStation(const string& stationId) {
  stations_.erase(stationId);
  vector<string> incident;
  for (const auto& entry : routes_) {
    const Route& route = entry.second;
    if (route.from == stationId || route.to == stationId) incident.push_back(route.id);
  }
  sort(incident.begin(), incident.end());
  for (const string& routeId : incident) routes_.erase(routeId);
  return incident;
}

vector<Station> Registry::allStations() const {
  vector<Station> result;
  for (const auto& entry : stations_) result.push_back(entry.second);
  sort(result.begin(), result.end(), [](const Station& left, const Station& right) {
    return left.id < right.id;
  });
  return result;
}

vector<Route> Registry::allRoutes() const {
  vector<Route> result;
  for (const auto& entry : routes_) result.push_back(entry.second);
  sort(result.begin(), result.end(), [](const Route& left, const Route& right) {
    return left.id < right.id;
  });
  return result;
}

vector<Route> Registry::routesFrom(const string& stationId) const {
  vector<Route> result;
  for (const Route& route : allRoutes()) {
    if (route.from == stationId && route.status == "open") result.push_back(route);
  }
  return result;
}

Snapshot Registry::snapshot() const {
  Snapshot state;
  state.stations = stations_;
  state.routes = routes_;
  return state;
}

void Registry::restore(const Snapshot& state) {
  stations_ = state.stations;
  routes_ = state.routes;
}

}  // namespace engine
