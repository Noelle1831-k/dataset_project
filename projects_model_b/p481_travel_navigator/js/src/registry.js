"use strict";

const { cloneRoute } = require("./domain.js");

function createRegistry() {
  const routes = new Map();
  let adds = 0;
  let updates = 0;
  let removes = 0;

  function add(route) {
    if (routes.has(route.id)) {
      return "ERR DUPLICATE";
    }
    routes.set(route.id, cloneRoute(route));
    adds += 1;
    return null;
  }

  function get(id) {
    return routes.get(id) || null;
  }

  function replaceExisting(route) {
    routes.set(route.id, cloneRoute(route));
    updates += 1;
  }

  function remove(id) {
    if (!routes.has(id)) {
      return "ERR NOT_FOUND";
    }
    routes.delete(id);
    removes += 1;
    return null;
  }

  function replaceAll(nextRoutes) {
    routes.clear();
    for (const [id, route] of nextRoutes.entries()) {
      routes.set(id, cloneRoute(route));
    }
    adds = routes.size;
    updates = 0;
    removes = 0;
  }

  function allRoutes() {
    return Array.from(routes.keys()).sort().map((id) => routes.get(id));
  }

  function count() {
    return routes.size;
  }

  function places() {
    const found = new Set();
    for (const route of routes.values()) {
      found.add(route.src);
      found.add(route.dst);
    }
    return Array.from(found).sort();
  }

  function routeMap() {
    return routes;
  }

  return {
    add, get, replaceExisting, remove, replaceAll, allRoutes, count, places, routeMap,
    counters: () => ({ adds, updates, removes }),
  };
}

module.exports = { createRegistry };
