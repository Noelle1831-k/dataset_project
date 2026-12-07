"use strict";
// Indexed repository factory with deterministic snapshots.
const { CityError } = require("./domain");

function createRegistry() {
  const stations = new Map();
  const routes = new Map();

  function hasAny(entityId) {
    return stations.has(entityId) || routes.has(entityId);
  }

  function addStation(station) {
    if (hasAny(station.id)) throw new CityError("DUPLICATE");
    stations.set(station.id, station);
  }

  function addRoute(route) {
    if (hasAny(route.id)) throw new CityError("DUPLICATE");
    routes.set(route.id, route);
  }

  function station(stationId) {
    return stations.get(stationId);
  }

  function route(routeId) {
    return routes.get(routeId);
  }

  function removeRoute(routeId) {
    routes.delete(routeId);
  }

  function removeStation(stationId) {
    stations.delete(stationId);
    const incident = [];
    for (const item of routes.values()) {
      if (item.from === stationId || item.to === stationId) incident.push(item.id);
    }
    incident.sort();
    for (const routeId of incident) routes.delete(routeId);
    return incident;
  }

  function allStations() {
    return [...stations.values()].sort((left, right) => left.id.localeCompare(right.id));
  }

  function allRoutes() {
    return [...routes.values()].sort((left, right) => left.id.localeCompare(right.id));
  }

  function routesFrom(stationId) {
    return allRoutes().filter((item) => item.from === stationId && item.status === "open");
  }

  function snapshot() {
    return {
      stations: new Map([...stations].map(([key, value]) => [key, { ...value }])),
      routes: new Map([...routes].map(([key, value]) => [key, { ...value }]))
    };
  }

  function restore(state) {
    stations.clear();
    routes.clear();
    for (const [key, value] of state.stations) stations.set(key, { ...value });
    for (const [key, value] of state.routes) routes.set(key, { ...value });
  }

  return {
    hasAny, addStation, addRoute, station, route, removeRoute,
    removeStation, allStations, allRoutes, routesFrom, snapshot, restore
  };
}

module.exports = { createRegistry };
