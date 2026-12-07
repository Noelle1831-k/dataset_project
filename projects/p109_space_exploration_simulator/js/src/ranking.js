"use strict";

// Deterministic two-key ranking for ships and colonies.

const store = require("./store");

function colonyIncome(game, colony) {
  const row = store.planet(colony.pid);
  return Math.floor((row[4] * colony.pop) / 100);
}

function compareShips(game, left, right) {
  const leftPower = store.power(game, left);
  const rightPower = store.power(game, right);
  if (leftPower !== rightPower) {
    return rightPower - leftPower;
  }
  return left.id - right.id;
}

function rankShips(game, ships) {
  return ships.slice().sort((left, right) => compareShips(game, left, right));
}

function topShips(game, ships, limit) {
  const ordered = rankShips(game, ships);
  if (limit >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, limit);
}

function compareColonies(game, left, right) {
  const leftIncome = colonyIncome(game, left);
  const rightIncome = colonyIncome(game, right);
  if (leftIncome !== rightIncome) {
    return rightIncome - leftIncome;
  }
  return left.pid - right.pid;
}

function rankColonies(game, colonies) {
  return colonies.slice().sort((left, right) => compareColonies(game, left, right));
}

function techRows(game) {
  const rows = [];
  for (let tid = 1; tid <= store.TECHS.length; tid += 1) {
    const row = store.TECHS[tid - 1];
    const level = store.techLevel(game, tid);
    rows.push([tid, row[0], level, level * row[2]]);
  }
  return rows;
}

module.exports = {
  colonyIncome, compareShips, rankShips, topShips,
  compareColonies, rankColonies, techRows,
};
