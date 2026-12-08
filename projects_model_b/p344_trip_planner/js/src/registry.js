"use strict";

function createRegistry() {
  const routes = new Map();

  function put(route) {
    routes.set(route.id, route);
  }

  function get(id) {
    return routes.get(id);
  }

  function has(id) {
    return routes.has(id);
  }

  function remove(id) {
    const route = routes.get(id);
    if (route !== undefined) routes.delete(id);
    return route;
  }

  function values() {
    return Array.from(routes.values());
  }

  function count() {
    return routes.size;
  }

  function totalCost() {
    let total = 0;
    for (const route of routes.values()) total += route.cost;
    return total;
  }

  function totalDuration() {
    let total = 0;
    for (const route of routes.values()) total += route.duration;
    return total;
  }

  function maxDistance() {
    let largest = 0;
    for (const route of routes.values()) {
      if (route.distance > largest) largest = route.distance;
    }
    return largest;
  }

  return { put, get, has, remove, values, count, totalCost, totalDuration, maxDistance };
}

module.exports = { createRegistry };
