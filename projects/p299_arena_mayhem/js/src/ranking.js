"use strict";

function rankCompare(a, b) {
  const sa = a.alive ? 0 : 1;
  const sb = b.alive ? 0 : 1;
  if (sa !== sb) {
    return sa - sb;
  }
  if (a.kills !== b.kills) {
    return b.kills - a.kills;
  }
  if (a.hp !== b.hp) {
    return b.hp - a.hp;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function rankedFighters(fighters) {
  return fighters.slice().sort(rankCompare);
}

function topK(fighters, limit) {
  const ordered = rankedFighters(fighters);
  let cap = limit;
  if (cap > ordered.length) {
    cap = ordered.length;
  }
  return ordered.slice(0, cap);
}

function weaponLeader(arena) {
  const counts = {};
  for (const f of arena.living()) {
    counts[f.weapon] = (counts[f.weapon] || 0) + 1;
  }
  let best = "NONE";
  let bestCount = 0;
  const names = Object.keys(counts).sort();
  for (const name of names) {
    if (counts[name] > bestCount) {
      best = name;
      bestCount = counts[name];
    }
  }
  return best;
}

module.exports = { rankCompare, rankedFighters, topK, weaponLeader };
