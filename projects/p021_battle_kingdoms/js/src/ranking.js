"use strict";

function compare(left, right) {
  const scoreLeft = left.score();
  const scoreRight = right.score();
  if (scoreLeft !== scoreRight) {
    return scoreLeft > scoreRight ? -1 : 1;
  }
  if (left.army !== right.army) {
    return left.army > right.army ? -1 : 1;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rank(store, limit) {
  if (limit < 1) {
    return "ERR ARG";
  }
  const pool = store.aliveIds().map((kid) => store.get(kid));
  pool.sort(compare);
  const rows = pool.slice(0, limit);
  if (rows.length === 0) {
    return "RANK 0";
  }
  const lines = [];
  let position = 1;
  for (const kingdom of rows) {
    lines.push("RANK " + position + " " + kingdom.id + " " + kingdom.score() + " " + kingdom.army);
    position += 1;
  }
  return lines.join("\n");
}

function leader(store) {
  const pool = store.aliveIds().map((kid) => store.get(kid));
  if (pool.length === 0) {
    return null;
  }
  let best = pool[0];
  for (const kingdom of pool) {
    if (compare(kingdom, best) < 0) {
      best = kingdom;
    }
  }
  return best;
}

module.exports = { compare, rank, leader };
