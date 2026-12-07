"use strict";

const store = require("./store");

function deptScore(level, invested) {
  let bonus = Math.floor(invested / 1000);
  if (bonus > 99999) {
    bonus = 99999;
  }
  return level * 100000 + bonus;
}

function compareRows(left, right) {
  if (left.level !== right.level) {
    return right.level - left.level;
  }
  if (left.invested !== right.invested) {
    return right.invested - left.invested;
  }
  if (left.name < right.name) {
    return -1;
  }
  if (left.name > right.name) {
    return 1;
  }
  return 0;
}

function rankRows(state) {
  const rows = [];
  for (const name of store.DEPTS) {
    const level = state.levels[name];
    const invested = state.deptInvest[name];
    rows.push({ name: name, level: level, invested: invested, score: deptScore(level, invested) });
  }
  rows.sort(compareRows);
  return rows;
}

function rankLines(state) {
  const rows = rankRows(state);
  const lines = [];
  let position = 1;
  for (const row of rows) {
    lines.push("RANK " + position + " " + row.name + " " + row.level + " " + row.invested + " " + row.score);
    position += 1;
  }
  return lines;
}

module.exports = { deptScore, rankRows, rankLines };
