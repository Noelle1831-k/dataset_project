"use strict";

const parser = require("./parser");
const store = require("./store");

const QUERY_RADIUS_MAX = 30;

function chebyshev(ax, ay, bx, by) {
  let dx = ax - bx;
  if (dx < 0) {
    dx = -dx;
  }
  let dy = ay - by;
  if (dy < 0) {
    dy = -dy;
  }
  if (dx > dy) {
    return dx;
  }
  return dy;
}

function inRadius(enemy, cx, cy, radius) {
  return chebyshev(enemy.x, enemy.y, cx, cy) <= radius;
}

function scan(state, cx, cy, radius) {
  const hits = [];
  const alive = store.aliveEnemies(state);
  for (let i = 0; i < alive.length; i += 1) {
    const enemy = alive[i];
    const dist = chebyshev(enemy.x, enemy.y, cx, cy);
    if (dist <= radius) {
      hits.push([dist, enemy.id, enemy]);
    }
  }
  let index = 1;
  while (index < hits.length) {
    const cursor = hits[index];
    let pos = index;
    while (pos > 0 && hits[pos - 1][0] > cursor[0]) {
      hits[pos] = hits[pos - 1];
      pos -= 1;
    }
    while (pos > 0 && hits[pos - 1][0] === cursor[0] && hits[pos - 1][1] > cursor[1]) {
      hits[pos] = hits[pos - 1];
      pos -= 1;
    }
    hits[pos] = cursor;
    index += 1;
  }
  return hits;
}

function opQuery(state, args) {
  if (state.width === 0) {
    return parser.fail("NO_INIT");
  }
  if (args.length !== 3) {
    return parser.fail("ARGS");
  }
  const cx = parser.boundedUint(args[0], 0, state.width - 1);
  const cy = parser.boundedUint(args[1], 0, state.height - 1);
  const radius = parser.boundedUint(args[2], 0, QUERY_RADIUS_MAX);
  if (cx === null || cy === null || radius === null) {
    return parser.fail("DOMAIN");
  }
  const hits = scan(state, cx, cy, radius);
  const lines = ["QUERY " + hits.length];
  for (let i = 0; i < hits.length; i += 1) {
    const dist = hits[i][0];
    const enemy = hits[i][2];
    lines.push("E " + enemy.id + " " + enemy.x + " " + enemy.y + " " + enemy.hp + " " + dist);
  }
  return lines.join("\n");
}

function nearest(state, cx, cy) {
  let best = null;
  let bestDist = 0;
  const alive = store.aliveEnemies(state);
  for (let i = 0; i < alive.length; i += 1) {
    const enemy = alive[i];
    const dist = chebyshev(enemy.x, enemy.y, cx, cy);
    if (best === null || dist < bestDist) {
      best = enemy;
      bestDist = dist;
    } else if (dist === bestDist && enemy.id < best.id) {
      best = enemy;
    }
  }
  return best;
}

module.exports = { QUERY_RADIUS_MAX, chebyshev, inRadius, scan, opQuery, nearest };
