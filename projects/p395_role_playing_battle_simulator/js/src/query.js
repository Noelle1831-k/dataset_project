"use strict";

const { parseQuery } = require("./parser");
const { idCompare } = require("./store");

function matches(unit, team, status) {
  if (team !== "ALL" && unit.team !== team) {
    return false;
  }
  if (status === "ALIVE") {
    return unit.hp > 0;
  }
  if (status === "DEAD") {
    return unit.hp === 0;
  }
  return true;
}

function query(battle, args) {
  const selector = parseQuery(args);
  const selected = battle.chars.filter((unit) => matches(unit, selector.team, selector.status));
  selected.sort((left, right) => idCompare(left.id, right.id));
  const lines = ["OK QUERY " + selected.length];
  for (const unit of selected) {
    lines.push([unit.id, unit.team, unit.hp, unit.atk, unit.def, unit.spd].join(" "));
  }
  return lines.join("\n");
}

module.exports = { matches, query };
