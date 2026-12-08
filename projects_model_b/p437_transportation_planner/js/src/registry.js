"use strict";

const { MODES, rebuildRoute } = require("./domain");

function createRegistry() {
  const routes = new Map();
  const modeCounts = {};
  for (const mode of MODES) {
    modeCounts[mode] = 0;
  }

  function count() {
    return routes.size;
  }

  function get(rid) {
    return routes.get(rid);
  }

  function add(route) {
    routes.set(route.rid, route);
    modeCounts[route.mode] += 1;
  }

  function update(rid, field, value) {
    const route = routes.get(rid);
    if (field === "dist") {
      route.dist_m = value;
    } else if (field === "dur") {
      route.dur_min = value;
    } else {
      route.cost_cents = value;
    }
  }

  function remove(rid) {
    const route = routes.get(rid);
    routes.delete(rid);
    modeCounts[route.mode] -= 1;
    return route;
  }

  function ordered() {
    const ids = Array.from(routes.keys()).sort();
    return ids.map((rid) => routes.get(rid));
  }

  function totals() {
    let dist = 0;
    let dur = 0;
    let cost = 0;
    for (const route of routes.values()) {
      dist += route.dist_m;
      dur += route.dur_min;
      cost += route.cost_cents;
    }
    return { dist, dur, cost };
  }

  function exportState() {
    const state = new Map();
    for (const [rid, route] of routes.entries()) {
      state.set(rid, [route.mode, route.dist_m, route.dur_min, route.cost_cents]);
    }
    return state;
  }

  function load(state) {
    routes.clear();
    for (const mode of MODES) {
      modeCounts[mode] = 0;
    }
    for (const [rid, snap] of state.entries()) {
      const route = rebuildRoute(rid, snap);
      routes.set(rid, route);
      modeCounts[route.mode] += 1;
    }
  }

  function modeTotal(mode) {
    return modeCounts[mode] || 0;
  }

  return { count, get, add, update, remove, ordered, totals, exportState, load, modeTotal };
}

module.exports = { createRegistry };
