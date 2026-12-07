"use strict";

const { parseStats } = require("./parser");
const { idCompare } = require("./store");

function collect(battle, team) {
  return battle.chars.filter((unit) => team === "ALL" || unit.team === team);
}

function bestUnit(units) {
  const alive = units.filter((unit) => unit.hp > 0);
  if (alive.length === 0) {
    return null;
  }
  alive.sort((left, right) => (right.power() - left.power()) || idCompare(left.id, right.id));
  return alive[0];
}

function stats(battle, args) {
  const team = parseStats(args);
  const units = collect(battle, team);
  let alive = 0;
  let totalHp = 0;
  let totalPower = 0;
  for (const unit of units) {
    if (unit.hp > 0) {
      alive += 1;
    }
    totalHp += unit.hp;
    totalPower += unit.power();
  }
  const count = units.length;
  const avgHp = count === 0 ? 0 : Math.floor(totalHp / count);
  const avgPower = count === 0 ? 0 : Math.floor(totalPower / count);
  const best = bestUnit(units);
  const bestId = best === null ? "-" : best.id;
  return ["OK STATS", count, alive, totalHp, avgHp, avgPower, bestId].join(" ");
}

module.exports = { collect, bestUnit, stats };
