"use strict";
const { TERRAINS, scoreOf } = require("./domain");
const { ParseError, decodeInt } = require("./lexer");
function bound(pairs, key, low, high) {
  if (!(key in pairs)) return undefined;
  const value = decodeInt(pairs[key]);
  if (value < low || value > high) throw new ParseError("RANGE");
  return value;
}
function rejectExtra(pairs, allowed) {
  if (Object.keys(pairs).some((key) => !allowed.includes(key))) throw new ParseError("ARG");
}
function filterRows(items, pairs) {
  rejectExtra(pairs, ["faction", "terrain", "min_troops", "max_supply", "min_score", "sort", "limit"]);
  if ("terrain" in pairs && !TERRAINS.includes(pairs.terrain)) throw new ParseError("ARG");
  const minTroops = bound(pairs, "min_troops", 0, 9999);
  const maxSupply = bound(pairs, "max_supply", 0, 9999);
  const minScore = bound(pairs, "min_score", 0, 100000);
  const limit = "limit" in pairs ? bound(pairs, "limit", 1, 64) : 64;
  const sort = pairs.sort === undefined ? "id" : pairs.sort;
  if (!["id", "score", "troops"].includes(sort)) throw new ParseError("ARG");
  const rows = items.filter((item) =>
    (!("faction" in pairs) || item.faction === pairs.faction) &&
    (!("terrain" in pairs) || item.terrain === pairs.terrain) &&
    (minTroops === undefined || item.troops >= minTroops) &&
    (maxSupply === undefined || item.supply <= maxSupply) &&
    (minScore === undefined || scoreOf(item) >= minScore));
  rows.sort((a, b) => {
    if (sort === "score" && scoreOf(a) !== scoreOf(b)) return scoreOf(a) - scoreOf(b);
    if (sort === "troops" && a.troops !== b.troops) return a.troops - b.troops;
    return a.tid < b.tid ? -1 : (a.tid > b.tid ? 1 : 0);
  });
  return rows.slice(0, limit);
}
function rankRows(items, pairs) {
  rejectExtra(pairs, ["limit"]);
  const limit = "limit" in pairs ? bound(pairs, "limit", 1, 64) : 3;
  const rows = items.slice().sort((a, b) => {
    if (scoreOf(a) !== scoreOf(b)) return scoreOf(b) - scoreOf(a);
    if (a.troops !== b.troops) return b.troops - a.troops;
    return a.tid < b.tid ? -1 : (a.tid > b.tid ? 1 : 0);
  });
  return rows.slice(0, limit);
}
module.exports = { filterRows, rankRows };
