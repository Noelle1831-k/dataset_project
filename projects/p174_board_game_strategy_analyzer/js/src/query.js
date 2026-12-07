"use strict";

const { parseIntStrict, inRange } = require("./parser");
const { orderRows } = require("./ranking");

const POWER_MAX = 10000;

function parseFilter(argv, lanes) {
  if (argv.length !== 3) {
    return null;
  }
  const rawLane = argv[0];
  const low = parseIntStrict(argv[1]);
  const high = parseIntStrict(argv[2]);
  let lane = null;
  if (rawLane.toUpperCase() !== "ALL") {
    lane = parseIntStrict(rawLane);
    if (!inRange(lane, 0, lanes - 1)) {
      return null;
    }
  }
  if (!inRange(low, 0, POWER_MAX)) {
    return null;
  }
  if (!inRange(high, 0, POWER_MAX)) {
    return null;
  }
  if (low > high) {
    return null;
  }
  return { lane: lane, low: low, high: high };
}

function matches(strat, lane, low, high) {
  if (lane !== null && strat.lane !== lane) {
    return false;
  }
  if (strat.power < low || strat.power > high) {
    return false;
  }
  return true;
}

function collect(store, lane, low, high) {
  const rows = [];
  const values = Array.from(store.items.values());
  for (const strat of values) {
    if (matches(strat, lane, low, high)) {
      rows.push(strat);
    }
  }
  return orderRows(rows);
}

function rowLine(strat) {
  return "ROW " + strat.sid + " " + strat.name + " " + strat.lane + " " + strat.power + " " +
    strat.games + " " + strat.wins + " " + strat.turns;
}

function runQuery(store, argv) {
  const parsed = parseFilter(argv, store.lanes);
  if (parsed === null) {
    return ["ERR ARG"];
  }
  const rows = collect(store, parsed.lane, parsed.low, parsed.high);
  const lines = rows.map((strat) => rowLine(strat));
  lines.push("END " + rows.length);
  return lines;
}

module.exports = { parseFilter, matches, collect, rowLine, runQuery };
