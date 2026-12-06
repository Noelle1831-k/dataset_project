"use strict";

function newPlayer(pid, x, y, hp, squad) {
  return { id: pid, x: x, y: y, hp: hp, kills: 0, weapon: 0, vest: 0, squad: squad };
}

function newArena(n) {
  return { n: n, zw: n, zh: n, players: {}, hist: [], kills: 0, turns: 0 };
}

function hasArena(a) {
  return a !== null && a !== undefined && a.n > 0;
}

function inBounds(a, x, y) {
  if (x < 0 || y < 0) {
    return false;
  }
  if (x >= a.n || y >= a.n) {
    return false;
  }
  return true;
}

function inZone(a, x, y) {
  if (x < 0 || y < 0) {
    return false;
  }
  if (x >= a.zw || y >= a.zh) {
    return false;
  }
  return true;
}

function clamp(v, lo, hi) {
  if (v < lo) {
    return lo;
  }
  if (v > hi) {
    return hi;
  }
  return v;
}

function hasPlayer(a, pid) {
  return Object.prototype.hasOwnProperty.call(a.players, pid);
}

function getPlayer(a, pid) {
  if (!hasPlayer(a, pid)) {
    return null;
  }
  return a.players[pid];
}

function countAlive(a) {
  let total = 0;
  for (const pid of Object.keys(a.players)) {
    if (a.players[pid].hp > 0) {
      total += 1;
    }
  }
  return total;
}

function alivePlayers(a) {
  const out = [];
  for (const pid of Object.keys(a.players)) {
    const p = a.players[pid];
    if (p.hp > 0) {
      out.push(p);
    }
  }
  return out;
}

function removePlayer(a, pid) {
  if (hasPlayer(a, pid)) {
    delete a.players[pid];
    return true;
  }
  return false;
}

function chebyshev(p, q) {
  let dx = p.x - q.x;
  let dy = p.y - q.y;
  if (dx < 0) {
    dx = -dx;
  }
  if (dy < 0) {
    dy = -dy;
  }
  return dx > dy ? dx : dy;
}

function zoneDamage(a, dmg) {
  const doomed = [];
  for (const pid of Object.keys(a.players)) {
    const p = a.players[pid];
    if (!inZone(a, p.x, p.y)) {
      p.hp -= dmg;
      if (p.hp < 0) {
        p.hp = 0;
      }
      if (p.hp === 0) {
        doomed.push(pid);
      }
    }
  }
  for (const pid of doomed) {
    removePlayer(a, pid);
  }
  return doomed.length;
}

module.exports = { newPlayer, newArena, hasArena, inBounds, inZone, clamp, hasPlayer,
  getPlayer, countAlive, alivePlayers, removePlayer, chebyshev, zoneDamage };
