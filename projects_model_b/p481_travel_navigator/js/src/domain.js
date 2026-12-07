"use strict";

const MODES = Object.freeze(["WALK", "BUS", "METRO", "TAXI", "BIKE"]);
const MODE_SET = new Set(MODES);
const ROUTE_FIELDS = Object.freeze(["minutes", "km", "cost", "safety"]);
const LIMITS = Object.freeze({
  minutes: [1, 1440],
  km: [1, 10000],
  cost: [0, 100000],
  safety: [0, 100],
});

function validMode(mode) {
  return MODE_SET.has(mode);
}

function inBounds(field, value) {
  const range = LIMITS[field];
  return typeof value === "number" && value >= range[0] && value <= range[1];
}

function createRoute(id, src, dst, mode, minutes, km, cost, safety) {
  return { id, src, dst, mode, minutes, km, cost, safety };
}

function cloneRoute(route) {
  return createRoute(
    route.id, route.src, route.dst, route.mode,
    route.minutes, route.km, route.cost, route.safety
  );
}

function buildRoute(id, src, dst, mode, minutes, km, cost, safety) {
  if (src === dst) {
    return { route: null, error: "ERR ARG" };
  }
  if (!validMode(mode)) {
    return { route: null, error: "ERR MODE" };
  }
  const fields = { minutes, km, cost, safety };
  for (const field of ROUTE_FIELDS) {
    if (fields[field] === null || !inBounds(field, fields[field])) {
      return { route: null, error: "ERR BOUNDS" };
    }
  }
  return { route: createRoute(id, src, dst, mode, minutes, km, cost, safety), error: null };
}

function replaceRoute(route, field, value) {
  if (field === "mode") {
    if (!validMode(value)) {
      return { route: null, error: "ERR MODE" };
    }
    const next = cloneRoute(route);
    next.mode = value;
    return { route: next, error: null };
  }
  if (!LIMITS[field]) {
    return { route: null, error: "ERR FIELD" };
  }
  if (value === null || !inBounds(field, value)) {
    return { route: null, error: "ERR BOUNDS" };
  }
  const next = cloneRoute(route);
  next[field] = value;
  return { route: next, error: null };
}

module.exports = {
  MODES, MODE_SET, ROUTE_FIELDS, LIMITS,
  validMode, inBounds, createRoute, cloneRoute, buildRoute, replaceRoute,
};
