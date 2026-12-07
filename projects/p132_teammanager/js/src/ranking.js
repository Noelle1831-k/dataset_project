"use strict";

const store = require("./store");

function better(left, right) {
  const leftPower = store.playerPower(left);
  const rightPower = store.playerPower(right);
  if (leftPower !== rightPower) {
    return leftPower > rightPower;
  }
  if (left.skill !== right.skill) {
    return left.skill > right.skill;
  }
  return left.id < right.id;
}

function selectTop(players, limit) {
  const pool = players.slice();
  const picked = [];
  const want = limit < pool.length ? limit : pool.length;
  for (let slot = 0; slot < want; slot += 1) {
    let best = slot;
    for (let idx = slot + 1; idx < pool.length; idx += 1) {
      if (better(pool[idx], pool[best])) {
        best = idx;
      }
    }
    if (best !== slot) {
      const held = pool[slot];
      pool[slot] = pool[best];
      pool[best] = held;
    }
    picked.push(pool[slot]);
  }
  return picked;
}

function view(state, limit) {
  const rows = selectTop(state.players, limit);
  const lines = [];
  for (let pos = 0; pos < rows.length; pos += 1) {
    const player = rows[pos];
    lines.push("RANK " + (pos + 1) + " " + player.id + " " + store.playerPower(player));
  }
  lines.push("END " + rows.length);
  return lines;
}

module.exports = { better, selectTop, view };
