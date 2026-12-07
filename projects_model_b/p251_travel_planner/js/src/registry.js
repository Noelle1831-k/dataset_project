"use strict";
// Indexed route repository created by a module-closure factory.

const { MODES, DomainError, copyOf } = require("./domain");

function createRegistry() {
  const items = new Map();

  function size() {
    return items.size;
  }

  function get(rid) {
    const route = items.get(rid);
    if (route === undefined) throw new DomainError("NOT_FOUND");
    return route;
  }

  function has(rid) {
    return items.has(rid);
  }

  function add(route) {
    if (items.has(route.rid)) throw new DomainError("DUPLICATE");
    items.set(route.rid, route);
    return route;
  }

  function replace(route) {
    if (!items.has(route.rid)) throw new DomainError("NOT_FOUND");
    items.set(route.rid, route);
    return route;
  }

  function remove(rid) {
    const route = get(rid);
    items.delete(rid);
    return route;
  }

  function allRoutes() {
    const routes = [];
    for (const route of items.values()) routes.push(route);
    return routes;
  }

  function snapshot() {
    const routes = [];
    for (const route of items.values()) routes.push(copyOf(route));
    return routes;
  }

  function load(snapshotData) {
    items.clear();
    for (const route of snapshotData) items.set(route.rid, copyOf(route));
  }

  function modeCounts() {
    const counts = {};
    for (const mode of MODES) counts[mode] = 0;
    for (const route of items.values()) counts[route.mode] += 1;
    return counts;
  }

  return { size, get, has, add, replace, remove, allRoutes, snapshot, load, modeCounts };
}

module.exports = { createRegistry };
