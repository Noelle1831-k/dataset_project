"use strict";

const { validCity, isMode } = require("./parser");

function listRoutes(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const origin = tokens[1];
  const dest = tokens[2];
  if (!validCity(origin) || !validCity(dest)) {
    return ["ERR ARG"];
  }
  const matches = [];
  for (const route of store.sortedRoutes()) {
    if (route.origin === origin && route.dest === dest) {
      matches.push(route);
    }
  }
  const lines = ["LIST " + matches.length];
  for (const route of matches) {
    lines.push("R " + route.rid + " " + route.origin + " " + route.dest +
      " " + route.distance + " " + route.minutes + " " + route.cost +
      " " + route.traffic);
  }
  return lines;
}

function edgeWeight(route, mode) {
  if (mode === "short") {
    return route.minutes * (100 + route.traffic);
  }
  if (mode === "cheap") {
    return route.cost * 100 + route.minutes;
  }
  return route.traffic * 100 + route.minutes;
}

function better(candidate, current) {
  if (current === undefined) {
    return true;
  }
  if (candidate.weight !== current.weight) {
    return candidate.weight < current.weight;
  }
  if (candidate.ids.length !== current.ids.length) {
    return candidate.ids.length < current.ids.length;
  }
  for (let i = 0; i < candidate.ids.length; i += 1) {
    if (candidate.ids[i] !== current.ids[i]) {
      return candidate.ids[i] < current.ids[i];
    }
  }
  return false;
}

function planTrip(store, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARG"];
  }
  const origin = tokens[1];
  const dest = tokens[2];
  const mode = tokens[3];
  if (!validCity(origin) || !validCity(dest) || !isMode(mode)) {
    return ["ERR ARG"];
  }
  if (origin === dest) {
    return ["ERR SAME_CITY"];
  }
  const routes = store.sortedRoutes();
  const state = new Map();
  state.set(origin, { weight: 0, minutes: 0, cost: 0, ids: [] });
  const passes = Math.max(1, store.cityCount());
  for (let pass = 0; pass < passes; pass += 1) {
    let changed = false;
    for (const route of routes) {
      const base = state.get(route.origin);
      if (base === undefined) {
        continue;
      }
      const candidate = {
        weight: base.weight + edgeWeight(route, mode),
        minutes: base.minutes + route.minutes,
        cost: base.cost + route.cost,
        ids: base.ids.concat([route.rid]),
      };
      if (better(candidate, state.get(route.dest))) {
        state.set(route.dest, candidate);
        changed = true;
      }
    }
    if (!changed) {
      break;
    }
  }
  const final = state.get(dest);
  if (final === undefined) {
    return ["ERR NO_PATH"];
  }
  return ["PLAN " + final.weight + " " + final.minutes + " " + final.cost +
    " " + final.ids.length + " " + final.ids.join(",")];
}

module.exports = { listRoutes, edgeWeight, planTrip };
