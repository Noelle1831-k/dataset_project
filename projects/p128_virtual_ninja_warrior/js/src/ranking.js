"use strict";

const store = require("./store");

function comes_after(left, right) {
  if (left.threat < right.threat) {
    return true;
  }
  if (left.threat === right.threat && left.id > right.id) {
    return true;
  }
  return false;
}

function rank_enemies(enemies) {
  const ordered = enemies.slice();
  for (let index = 1; index < ordered.length; index += 1) {
    const current = ordered[index];
    let scan = index - 1;
    while (scan >= 0) {
      const left = ordered[scan];
      if (!comes_after(left, current)) {
        break;
      }
      ordered[scan + 1] = left;
      scan -= 1;
    }
    ordered[scan + 1] = current;
  }
  return ordered;
}

function top_k(state, k) {
  const living = store.alive_enemies(state);
  if (k < 1 || k > living.length) {
    return null;
  }
  const ordered = rank_enemies(living);
  return ordered.slice(0, k);
}

module.exports = { comes_after, rank_enemies, top_k };
