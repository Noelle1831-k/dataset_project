"use strict";

const { findTop, typeReportLines } = require("./query");
const { kingdomScore, scoreBuilding } = require("./ranking");

function meanLevel(kingdom) {
  const count = kingdom.buildings.length;
  if (count === 0) {
    return 0;
  }
  return Math.floor(kingdom.levelTotal() / count);
}

function statsLines(kingdom) {
  const score = kingdomScore(kingdom, scoreBuilding);
  const totalLevels = kingdom.levelTotal();
  const average = meanLevel(kingdom);
  const top = findTop(kingdom.buildings, scoreBuilding);
  const label = top !== null ? top.name : "-";
  const lines = [];
  lines.push(`STATS tick=${kingdom.tick} buildings=${kingdom.buildings.length} score=${score}`);
  lines.push(
    `RES gold=${kingdom.gold} food=${kingdom.food} stone=${kingdom.stone} ` +
      `prestige=${kingdom.prestige} defense=${kingdom.defense} army=${kingdom.army}`
  );
  lines.push(`AGG levels=${totalLevels} mean_level=${average} top=${label}`);
  for (const line of typeReportLines(kingdom)) {
    lines.push(line);
  }
  lines.push("END");
  return lines;
}

module.exports = { meanLevel, statsLines };
