"use strict";

const { YIELD } = require("./store");

function buildingBase(kind) {
  const out = YIELD[kind];
  return 2 * out[0] + 2 * out[1] + 2 * out[2] + 5 * out[3] + 3 * out[4] + 4 * out[5];
}

function scoreBuilding(building) {
  const base = buildingBase(building.kind);
  return base * building.level + 3 * building.level * building.level;
}

function ranked(kingdom) {
  const rows = kingdom.buildings.slice();
  rows.sort((a, b) => {
    const diff = scoreBuilding(b) - scoreBuilding(a);
    if (diff !== 0) {
      return diff;
    }
    return a.name < b.name ? -1 : a.name > b.name ? 1 : 0;
  });
  return rows;
}

function rankLines(kingdom, limit, scorer) {
  const rows = ranked(kingdom);
  const lines = [];
  let position = 1;
  for (const row of rows) {
    if (position > limit) {
      break;
    }
    lines.push(`RANK ${position} ${row.name} ${row.kind} L${row.level} score=${scorer(row)}`);
    position += 1;
  }
  lines.push(`END shown=${lines.length} total=${rows.length}`);
  return lines;
}

function kingdomScore(kingdom, scorer) {
  let total =
    kingdom.gold +
    2 * kingdom.food +
    2 * kingdom.stone +
    10 * kingdom.prestige +
    4 * kingdom.defense +
    3 * kingdom.army;
  for (const building of kingdom.buildings) {
    total += scorer(building);
  }
  return total;
}

module.exports = { buildingBase, scoreBuilding, ranked, rankLines, kingdomScore };
