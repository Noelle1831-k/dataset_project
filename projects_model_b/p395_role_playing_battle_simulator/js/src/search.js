"use strict";

const SORT_FIELDS = Object.freeze(["hp", "atk", "def", "spd", "energy"]);

function filterUnits(units, side, role) {
  return units.filter((unit) => (side === undefined || unit.side === side) && (role === undefined || unit.role === role));
}

function sortValue(unit, field) {
  return field === "def" ? unit.defense : unit[field];
}

function compareUnits(field) {
  return (left, right) => {
    const delta = sortValue(right, field) - sortValue(left, field);
    if (delta !== 0) return delta;
    return left.uid < right.uid ? -1 : left.uid > right.uid ? 1 : 0;
  };
}

function rankUnits(units, field = "hp", top = 20) {
  if (!SORT_FIELDS.includes(field)) throw new Error("sort");
  return units.slice().sort(compareUnits(field)).slice(0, top);
}

function reportRanks(units, field = "hp") {
  return rankUnits(units, field, units.length || 1).map((unit, index) => ({ index: index + 1, unit, value: sortValue(unit, field) }));
}

module.exports = { SORT_FIELDS, filterUnits, sortValue, rankUnits, reportRanks };
