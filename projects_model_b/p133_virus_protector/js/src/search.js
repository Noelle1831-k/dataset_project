"use strict";

const domain = require("./domain");
const { parseIntTok, validZone } = require("./lexer");

const ERR_ARG = "ERR ARG";

function filterItems(items, args) {
  if (args.length === 0) return { rows: null, error: ERR_ARG };
  const mode = args[0].toUpperCase();
  if (mode === "STATUS") {
    if (args.length !== 2) return { rows: null, error: ERR_ARG };
    const wanted = args[1].toUpperCase();
    if (wanted !== domain.ACTIVE && wanted !== domain.QUARANTINED) {
      return { rows: null, error: ERR_ARG };
    }
    const rows = items.filter((item) => domain.statusOf(item) === wanted);
    return { rows, error: null };
  }
  if (mode === "ZONE") {
    if (args.length !== 2 || !validZone(args[1])) {
      return { rows: null, error: ERR_ARG };
    }
    const rows = items.filter((item) => item.zone === args[1]);
    return { rows, error: null };
  }
  if (mode === "RISK") {
    if (args.length !== 3) return { rows: null, error: ERR_ARG };
    const low = parseIntTok(args[1], 0, 10000);
    const high = parseIntTok(args[2], 0, 10000);
    if (low === null || high === null || low > high) {
      return { rows: null, error: ERR_ARG };
    }
    const rows = items.filter((item) => low <= item.risk && item.risk <= high);
    return { rows, error: null };
  }
  return { rows: null, error: ERR_ARG };
}

function leaderboardKey(left, right) {
  if (left.risk !== right.risk) return right.risk - left.risk;
  if (left.threats !== right.threats) return right.threats - left.threats;
  if (left.id < right.id) return -1;
  return left.id > right.id ? 1 : 0;
}

function topK(items, count) {
  return items.slice().sort(leaderboardKey).slice(0, count);
}

module.exports = { filterItems, leaderboardKey, topK };
