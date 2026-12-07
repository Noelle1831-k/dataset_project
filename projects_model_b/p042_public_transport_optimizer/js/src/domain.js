"use strict";
const { CliError, parseId, parseIntValue, parseMode } = require("./lexer");
const MODES = ["BUS", "METRO", "TRAM", "RAIL"];
const REGISTER_KEYS = ["id", "mode", "distance", "minutes", "fare", "transfers", "comfort"];
const UPDATE_KEYS = ["mode", "distance", "minutes", "fare", "transfers", "comfort"];
function bounded(fields, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) throw new CliError("ERR_ARG");
  return parseIntValue(fields[key], low, high);
}
function createRoute(fields) {
  const mode = parseMode(fields.mode);
  if (MODES.indexOf(mode) < 0) throw new CliError("ERR_ARG");
  return { id: parseId(fields.id), mode,
    distance: bounded(fields, "distance", 1, 1000),
    minutes: bounded(fields, "minutes", 1, 1440),
    fare: bounded(fields, "fare", 0, 100000),
    transfers: bounded(fields, "transfers", 0, 10),
    comfort: bounded(fields, "comfort", 0, 100) };
}
function scoreRoute(route) {
  const raw = 10000 - route.distance * 6 - route.minutes * 4 - Math.floor(route.fare / 8)
    - route.transfers * 250 + route.comfort * 20;
  return Math.max(0, Math.min(20000, raw));
}
function updateRoute(route, fields) {
  if (Object.keys(fields).length < 1) throw new CliError("ERR_ARG");
  const next = { ...route };
  if (Object.prototype.hasOwnProperty.call(fields, "mode")) {
    const mode = parseMode(fields.mode);
    if (MODES.indexOf(mode) < 0) throw new CliError("ERR_ARG");
    next.mode = mode;
  }
  const specs = [["distance", 1, 1000], ["minutes", 1, 1440], ["fare", 0, 100000],
    ["transfers", 0, 10], ["comfort", 0, 100]];
  for (let i = 0; i < specs.length; i += 1) {
    const key = specs[i][0];
    if (Object.prototype.hasOwnProperty.call(fields, key)) {
      next[key] = parseIntValue(fields[key], specs[i][1], specs[i][2]);
    }
  }
  return next;
}
module.exports = { MODES, REGISTER_KEYS, UPDATE_KEYS, createRoute, scoreRoute, updateRoute };
