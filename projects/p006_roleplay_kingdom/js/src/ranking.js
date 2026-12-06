"use strict";

function score(structure, turn) {
  let base = structure.income * 100;
  base += structure.totalCost() * 10;
  const age = turn - structure.buildTurn;
  return base - age;
}

function compareRows(left, right) {
  if (left.points !== right.points) {
    return left.points > right.points ? -1 : 1;
  }
  if (left.sid < right.sid) {
    return -1;
  }
  if (left.sid > right.sid) {
    return 1;
  }
  return 0;
}

function rank(state, limit) {
  const rows = [];
  for (let index = 0; index < state.structures.length; index += 1) {
    const structure = state.structures[index];
    rows.push({
      points: score(structure, state.turn),
      sid: structure.sid,
      structure,
    });
  }
  rows.sort(compareRows);
  const bounded = limit > rows.length ? rows.length : limit;
  return rows.slice(0, bounded);
}

function render(state, limit) {
  const rows = rank(state, limit);
  if (rows.length === 0) {
    return "TOP_EMPTY";
  }
  const lines = [];
  for (let position = 0; position < rows.length; position += 1) {
    const row = rows[position];
    lines.push("TOP " + (position + 1) + " " + row.sid + " " +
      row.structure.kind + " " + row.points);
  }
  return lines.join("\n");
}

function topIncome(state) {
  let best = 0;
  for (let index = 0; index < state.structures.length; index += 1) {
    const structure = state.structures[index];
    if (best < structure.income) {
      best = structure.income;
    }
  }
  return best;
}

module.exports = { score, compareRows, rank, render, topIncome };
