"use strict";

const { squadScore } = require("./domain");

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function passesFilters(squad, filters) {
  if ("type" in filters && squad.unit !== filters.type) return false;
  if ("stance" in filters && squad.stance !== filters.stance) return false;
  if ("sector" in filters && squad.sector !== filters.sector) return false;
  if ("min_strength" in filters && squad.strength < filters.min_strength) return false;
  if ("max_strength" in filters && squad.strength > filters.max_strength) return false;
  return true;
}

function rankSquads(squads, mode) {
  if (mode === "name") {
    return squads.slice().sort((a, b) => compareIds(a.sid, b.sid));
  }
  if (mode === "strength") {
    return squads.slice().sort((a, b) => (b.strength - a.strength) || compareIds(a.sid, b.sid));
  }
  return squads.slice().sort((a, b) => (squadScore(b) - squadScore(a)) ||
    (b.strength - a.strength) || compareIds(a.sid, b.sid));
}

function query(registry, filters, mode, top) {
  const selected = registry.all().filter((squad) => passesFilters(squad, filters));
  const ranked = mode === "score"
    ? selected.slice().sort((a, b) => (squadScore(b) - squadScore(a)) ||
      (b.strength - a.strength) || compareIds(a.sid, b.sid))
    : rankSquads(selected, mode);
  return top === undefined ? ranked : ranked.slice(0, top);
}

module.exports = { compareIds, passesFilters, rankSquads, query };
