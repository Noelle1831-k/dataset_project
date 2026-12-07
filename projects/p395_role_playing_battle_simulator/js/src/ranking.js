"use strict";

const { parseRank } = require("./parser");
const { idCompare } = require("./store");

function powerOrder(units) {
  return units.slice().sort((left, right) => (right.power() - left.power())
    || (right.hp - left.hp) || idCompare(left.id, right.id));
}

function eligible(battle) {
  const result = [];
  for (const unit of battle.chars) {
    if (unit.hp <= 0) {
      continue;
    }
    result.push(unit);
  }
  return result;
}

function topAlive(battle, limit) {
  const ordered = powerOrder(eligible(battle));
  const rows = [];
  for (const unit of ordered) {
    if (rows.length >= limit) {
      break;
    }
    rows.push(unit);
  }
  return rows;
}

function rank(battle, args) {
  const limit = parseRank(args);
  const rows = topAlive(battle, limit);
  const lines = ["OK RANK " + rows.length];
  rows.forEach((unit, index) => {
    lines.push((index + 1) + " " + unit.id + " " + unit.power());
  });
  return lines.join("\n");
}

module.exports = { powerOrder, eligible, topAlive, rank };
