"use strict";
const { CliError, decodeFields, parseIntValue, parseMode } = require("./lexer");
const { MODES, scoreRoute } = require("./domain");
const SORT_KEYS = ["score", "time", "fare", "id"];
function resolveMode(fields) {
  const mode = parseMode(fields.mode);
  if (mode !== "ALL" && MODES.indexOf(mode) < 0) throw new CliError("ERR_ARG");
  return mode;
}
function compareIds(left, right) {
  return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
}
function compareRoutes(left, right, ordering) {
  if (ordering === "score") {
    const delta = scoreRoute(right) - scoreRoute(left);
    if (delta !== 0) return delta;
  }
  if (ordering === "score" || ordering === "time") {
    if (left.minutes !== right.minutes) return left.minutes - right.minutes;
  }
  if (ordering === "time" || ordering === "fare" || ordering === "score") {
    if (left.fare !== right.fare) return left.fare - right.fare;
  }
  return compareIds(left, right);
}
function filterRoutes(registry, tokens) {
  const allowed = ["mode", "max_minutes", "max_fare", "max_transfers", "sort"];
  const required = ["mode", "max_minutes", "max_fare", "max_transfers"];
  const fields = decodeFields(tokens, allowed, required);
  const mode = resolveMode(fields);
  const minutes = parseIntValue(fields.max_minutes, 1, 1440);
  const fare = parseIntValue(fields.max_fare, 0, 100000);
  const transfers = parseIntValue(fields.max_transfers, 0, 10);
  const ordering = fields.sort || "score";
  if (SORT_KEYS.indexOf(ordering) < 0) throw new CliError("ERR_ARG");
  const hits = registry.allRoutes().filter((route) => {
    return (mode === "ALL" || route.mode === mode)
      && route.minutes <= minutes && route.fare <= fare && route.transfers <= transfers;
  });
  hits.sort((left, right) => compareRoutes(left, right, ordering));
  return "FILTER count=" + hits.length + " ids="
    + (hits.length ? hits.map((route) => route.id).join(",") : "-");
}
function rankRoutes(registry, tokens) {
  const fields = decodeFields(tokens, ["mode", "k"], ["mode", "k"]);
  const mode = resolveMode(fields);
  const limit = parseIntValue(fields.k, 1, 50);
  const hits = registry.allRoutes().filter((route) => mode === "ALL" || route.mode === mode);
  if (hits.length === 0) throw new CliError("ERR_EMPTY");
  hits.sort((left, right) => compareRoutes(left, right, "score"));
  const chosen = hits.slice(0, limit);
  return "RANK count=" + chosen.length + " ids="
    + chosen.map((route) => route.id + ":" + scoreRoute(route)).join(",");
}
module.exports = { filterRoutes, rankRoutes, compareRoutes };
