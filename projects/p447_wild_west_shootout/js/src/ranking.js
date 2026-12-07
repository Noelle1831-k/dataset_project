"use strict";

const { filtered } = require("./query");

function compareFighters(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.power !== right.power) {
    return right.power - left.power;
  }
  return left.id - right.id;
}

function sortPool(pool) {
  pool.sort(compareFighters);
  return pool;
}

function ranked(game, limit, role) {
  const pool = filtered(game, role);
  const ordered = sortPool(pool);
  return ordered.slice(0, limit);
}

function render(game, limit, role) {
  const rows = ranked(game, limit, role);
  const lines = ["RANK " + String(rows.length)];
  let position = 1;
  for (const fighter of rows) {
    let line = String(position) + " " + String(fighter.id) + " " + fighter.role;
    line += " " + String(fighter.score) + " " + String(fighter.hp);
    line += " " + String(fighter.ammo) + " " + String(fighter.power);
    lines.push(line);
    position += 1;
  }
  return lines.join("\n");
}

module.exports = { compareFighters, sortPool, ranked, render };
