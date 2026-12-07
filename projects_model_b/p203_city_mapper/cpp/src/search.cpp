#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool isSortKey(const string& value) {
  return value == "minutes" || value == "fare" || value == "distance" || value == "id";
}

bool isOrder(const string& value) {
  return value == "asc" || value == "desc";
}

}  // namespace

namespace engine {

RouteQuery::RouteQuery(const Params& fields) {
  hasId = fields.has("id");
  if (hasId) id = fields.get("id");
  hasMode = fields.has("mode");
  if (hasMode) mode = checkedMode(fields.get("mode"));
  hasStatus = fields.has("status");
  if (hasStatus) status = checkedStatus(fields.get("status"));
  hasOrigin = fields.has("from");
  if (hasOrigin) origin = fields.get("from");
  hasTarget = fields.has("to");
  if (hasTarget) target = fields.get("to");
  minMinutes = checkedInt(decodeInt(fields, "min_minutes", false, 1), 1, 1440);
  maxMinutes = checkedInt(decodeInt(fields, "max_minutes", false, 1440), 1, 1440);
  minFare = checkedInt(decodeInt(fields, "min_fare", false, 0), 0, 100000);
  maxFare = checkedInt(decodeInt(fields, "max_fare", false, 100000), 0, 100000);
  sortKey = fields.get("sort", "id");
  order = fields.get("order", "asc");
  limit = checkedInt(decodeInt(fields, "limit", false, 100), 1, 100);
  if (!isSortKey(sortKey) || !isOrder(order)) throw CliError(Status::BadArg);
  if (minMinutes > maxMinutes || minFare > maxFare) throw CliError(Status::BadArg);
}

bool routeMatches(const Route& route, const RouteQuery& query) {
  if (query.hasId && route.id != query.id) return false;
  if (query.hasMode && route.mode != query.mode) return false;
  if (query.hasStatus && route.status != query.status) return false;
  if (query.hasOrigin && route.from != query.origin) return false;
  if (query.hasTarget && route.to != query.target) return false;
  if (route.minutes < query.minMinutes || route.minutes > query.maxMinutes) return false;
  if (route.fare < query.minFare || route.fare > query.maxFare) return false;
  return true;
}

vector<Route> selectRoutes(const vector<Route>& routes, const RouteQuery& query) {
  vector<Route> selected;
  for (const Route& route : routes) {
    if (routeMatches(route, query)) selected.push_back(route);
  }
  stable_sort(selected.begin(), selected.end(), [](const Route& left, const Route& right) {
    return left.id < right.id;
  });
  if (query.sortKey == "minutes") {
    stable_sort(selected.begin(), selected.end(), [&query](const Route& left, const Route& right) {
      return query.order == "asc" ? left.minutes < right.minutes : left.minutes > right.minutes;
    });
  } else if (query.sortKey == "fare") {
    stable_sort(selected.begin(), selected.end(), [&query](const Route& left, const Route& right) {
      return query.order == "asc" ? left.fare < right.fare : left.fare > right.fare;
    });
  } else if (query.sortKey == "distance") {
    stable_sort(selected.begin(), selected.end(), [&query](const Route& left, const Route& right) {
      return query.order == "asc" ? left.distance < right.distance : left.distance > right.distance;
    });
  } else {
    stable_sort(selected.begin(), selected.end(), [&query](const Route& left, const Route& right) {
      return query.order == "asc" ? left.id < right.id : left.id > right.id;
    });
  }
  if (static_cast<i64>(selected.size()) > query.limit) {
    selected.resize(static_cast<size_t>(query.limit));
  }
  return selected;
}

}  // namespace engine
