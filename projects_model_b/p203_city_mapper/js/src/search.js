"use strict";
// Predicate filtering, stable sorting, and top-K route selection.
const { CityError, checkedInt, checkedMode, checkedStatus } = require("./domain");
const SORT_KEYS = new Set(["minutes", "fare", "distance", "id"]);
const ORDERS = new Set(["asc", "desc"]);

function createRouteQuery(fields) {
  const query = {
    routeId: fields.id === undefined ? null : fields.id,
    mode: fields.mode === undefined ? null : checkedMode(fields.mode),
    status: fields.status === undefined ? null : checkedStatus(fields.status),
    origin: fields.from === undefined ? null : fields.from,
    target: fields.to === undefined ? null : fields.to,
    minMinutes: checkedInt(fields.min_minutes === undefined ? 1 : fields.min_minutes, 1, 1440),
    maxMinutes: checkedInt(fields.max_minutes === undefined ? 1440 : fields.max_minutes, 1, 1440),
    minFare: checkedInt(fields.min_fare === undefined ? 0 : fields.min_fare, 0, 100000),
    maxFare: checkedInt(fields.max_fare === undefined ? 100000 : fields.max_fare, 0, 100000),
    sortKey: fields.sort === undefined ? "id" : fields.sort,
    order: fields.order === undefined ? "asc" : fields.order,
    limit: checkedInt(fields.limit === undefined ? 100 : fields.limit, 1, 100)
  };
  if (!SORT_KEYS.has(query.sortKey) || !ORDERS.has(query.order)) throw new CityError("ARG");
  if (query.minMinutes > query.maxMinutes || query.minFare > query.maxFare) {
    throw new CityError("ARG");
  }
  return query;
}

function routeMatches(route, query) {
  if (query.routeId !== null && route.id !== query.routeId) return false;
  if (query.mode !== null && route.mode !== query.mode) return false;
  if (query.status !== null && route.status !== query.status) return false;
  if (query.origin !== null && route.from !== query.origin) return false;
  if (query.target !== null && route.to !== query.target) return false;
  if (route.minutes < query.minMinutes || route.minutes > query.maxMinutes) return false;
  if (route.fare < query.minFare || route.fare > query.maxFare) return false;
  return true;
}

function sortRoutes(routes, key, order) {
  return routes.sort((left, right) => {
    if (left[key] !== right[key]) {
      const ascending = left[key] < right[key] ? -1 : 1;
      return order === "desc" ? -ascending : ascending;
    }
    if (left.id === right.id) return 0;
    return left.id < right.id ? -1 : 1;
  });
}

function selectRoutes(routes, query) {
  const selected = routes.filter((route) => routeMatches(route, query));
  return sortRoutes(selected, query.sortKey, query.order).slice(0, query.limit);
}

module.exports = { SORT_KEYS, ORDERS, createRouteQuery, routeMatches, sortRoutes, selectRoutes };
