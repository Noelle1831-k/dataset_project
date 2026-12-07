"use strict";

const mutations = require("./mutations");
const store = require("./store");

function score(emp) {
  let base = Math.floor(emp.gold / 2) + Math.floor(emp.food / 3);
  base += Math.floor(emp.wood / 4);
  base += mutations.attackPower(emp) * 10;
  base += mutations.defenseValue(emp) * 5;
  base += emp.turn;
  return base;
}

function ratioPercent(part, whole) {
  if (whole <= 0) {
    return 0;
  }
  return Math.floor((part * 100) / whole);
}

function stats(emp, depth) {
  const lines = [];
  lines.push(`STAT gold ${emp.gold}`);
  lines.push(`STAT food ${emp.food}`);
  lines.push(`STAT wood ${emp.wood}`);
  lines.push(`STAT turn ${emp.turn}`);
  lines.push(`STAT power ${mutations.attackPower(emp)}`);
  lines.push(`STAT defense ${mutations.defenseValue(emp)}`);
  lines.push(`STAT upkeep ${mutations.upkeepValue(emp)}`);
  lines.push(`STAT buildings ${store.totalBuildings(emp)}`);
  lines.push(`STAT units ${store.totalUnits(emp)}`);
  lines.push(`STAT score ${score(emp)}`);
  lines.push(`STAT raids ${emp.raids}`);
  lines.push(`STAT wins ${emp.wins}`);
  lines.push(`STAT deserters ${emp.deserters}`);
  lines.push(`STAT winrate ${ratioPercent(emp.wins, emp.raids)}`);
  lines.push(`STAT depth ${depth}`);
  return lines;
}

module.exports = { score, ratioPercent, stats };
