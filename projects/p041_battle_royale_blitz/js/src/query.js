"use strict";

function alive(a) {
  const out = [];
  for (const pid of Object.keys(a.players)) {
    const p = a.players[pid];
    if (p.hp > 0) {
      out.push(p);
    }
  }
  return out;
}

function matches(p, squad, minHp, maxHp, weaponMin) {
  if (p.hp < 1) {
    return false;
  }
  if (squad !== null && squad !== undefined && p.squad !== squad) {
    return false;
  }
  if (minHp !== null && minHp !== undefined && p.hp < minHp) {
    return false;
  }
  if (maxHp !== null && maxHp !== undefined && p.hp > maxHp) {
    return false;
  }
  if (weaponMin !== null && weaponMin !== undefined && p.weapon < weaponMin) {
    return false;
  }
  return true;
}

function scan(a, squad, minHp, maxHp, weaponMin) {
  const out = [];
  for (const pid of Object.keys(a.players)) {
    const p = a.players[pid];
    if (matches(p, squad, minHp, maxHp, weaponMin)) {
      out.push(p);
    }
  }
  return out;
}

function inZone(a) {
  const out = [];
  for (const pid of Object.keys(a.players)) {
    const p = a.players[pid];
    if (p.hp < 1) {
      continue;
    }
    if (p.x < a.zw && p.y < a.zh) {
      out.push(p);
    }
  }
  return out;
}

function byIdPrefix(a, prefix) {
  const out = [];
  for (const pid of Object.keys(a.players)) {
    if (pid.startsWith(prefix)) {
      out.push(a.players[pid]);
    }
  }
  return out;
}

function countMatching(a, squad, minHp) {
  let n = 0;
  for (const pid of Object.keys(a.players)) {
    const p = a.players[pid];
    if (matches(p, squad, minHp, null, null)) {
      n += 1;
    }
  }
  return n;
}

function distinctSquads(players) {
  const seen = {};
  let total = 0;
  for (const p of players) {
    const name = p.squad;
    if (!Object.prototype.hasOwnProperty.call(seen, name)) {
      seen[name] = 1;
      total += 1;
    }
  }
  return total;
}

function maxWeapon(players) {
  let best = -1;
  for (const p of players) {
    if (p.weapon > best) {
      best = p.weapon;
    }
  }
  return best;
}

module.exports = { alive, matches, scan, inZone, byIdPrefix, countMatching,
  distinctSquads, maxWeapon };
