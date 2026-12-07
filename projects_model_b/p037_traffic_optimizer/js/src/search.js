"use strict";
const lex = require("./lexer");
const domain = require("./domain");

function filterRoads(registry, args) {
  const kv = lex.parseKv(args, ["status", "min_flow"]);
  const status = kv.status;
  if (!["open", "closed", "all"].includes(status)) throw new Error("ARG");
  const minimum = lex.decodeInt(kv.min_flow === undefined ? "0" : kv.min_flow, 0, 1e9);
  const rows = registry.ordered().filter((road) =>
    (status === "all" || domain.roadStatus(road) === status) && road.flow >= minimum);
  return [`OK FILTER status=${status} count=${rows.length} ` +
    `roads=${rows.length ? rows.map((road) => road.roadId).join(",") : "-"}`];
}

function topCongested(registry, limit) {
  const rows = registry.ordered().filter((road) => !road.closed);
  rows.sort((left, right) => {
    if (domain.congestionBps(left) !== domain.congestionBps(right)) {
      return domain.congestionBps(right) - domain.congestionBps(left);
    }
    if (left.accidents !== right.accidents) return right.accidents - left.accidents;
    return left.roadId < right.roadId ? -1 : (left.roadId > right.roadId ? 1 : 0);
  });
  return rows.slice(0, limit);
}

function renderTop(registry, limit) {
  const rows = topCongested(registry, limit);
  return rows.length ? rows.map((road) => road.roadId).join(",") : "-";
}

module.exports = { filterRoads, topCongested, renderTop };
