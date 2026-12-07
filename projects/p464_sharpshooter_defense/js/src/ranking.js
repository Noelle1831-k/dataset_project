"use strict";

// Nearest-target selection and deterministic multi-key ranking.

const { accBps } = require("./analytics");

function distanceTo(unit, enemy) {
  let dx = unit.x - enemy.x;
  if (dx < 0) {
    dx = -dx;
  }
  let dy = unit.y - enemy.y;
  if (dy < 0) {
    dy = -dy;
  }
  return dx + dy;
}

function selectTarget(state, unit) {
  let best = null;
  let bestDist = 0;
  for (let i = 0; i < state.enemies.length; i += 1) {
    const enemy = state.enemies[i];
    const dist = distanceTo(unit, enemy);
    if (dist > unit.reach) {
      continue;
    }
    if (best === null) {
      best = enemy;
      bestDist = dist;
      continue;
    }
    if (dist < bestDist || (dist === bestDist && enemy.id < best.id)) {
      best = enemy;
      bestDist = dist;
    }
  }
  return best;
}

function better(prev, cur) {
  if (prev.kills !== cur.kills) {
    return prev.kills > cur.kills;
  }
  const pa = accBps(prev);
  const ca = accBps(cur);
  if (pa !== ca) {
    return pa > ca;
  }
  return prev.id < cur.id;
}

function topUnits(state, k) {
  const ranked = [];
  for (let i = 0; i < state.units.length; i += 1) {
    ranked.push(state.units[i]);
  }
  for (let i = 1; i < ranked.length; i += 1) {
    const cur = ranked[i];
    let j = i - 1;
    while (j >= 0) {
      const prev = ranked[j];
      if (better(prev, cur)) {
        break;
      }
      ranked[j + 1] = prev;
      j -= 1;
    }
    ranked[j + 1] = cur;
  }
  return ranked.slice(0, k);
}

function topLines(state, k) {
  const lines = [`TOP ${k}`];
  const picked = topUnits(state, k);
  for (let i = 0; i < picked.length; i += 1) {
    const unit = picked[i];
    lines.push(
      `RANK ${i + 1} ${unit.id} KILLS=${unit.kills} ACC=${accBps(unit)} POWER=${unit.power}`
    );
  }
  return lines;
}

module.exports = { distanceTo, selectTarget, topUnits, topLines };
