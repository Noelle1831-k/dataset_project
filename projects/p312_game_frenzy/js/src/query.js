"use strict";

const MODE_ALL = "all";
const MODE_ALIVE = "alive";
const MODE_DEAD = "dead";
const MODE_HP = "hp";

function knownMode(mode) {
  return mode === MODE_ALL || mode === MODE_ALIVE || mode === MODE_DEAD || mode === MODE_HP;
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function match(fighter, mode, low, high) {
  if (mode === MODE_ALIVE) {
    return fighter.alive;
  }
  if (mode === MODE_DEAD) {
    return !fighter.alive;
  }
  if (mode === MODE_HP) {
    return fighter.hp >= low && fighter.hp <= high;
  }
  return true;
}

function collect(world, mode, low, high) {
  const hits = [];
  for (let index = 0; index < world.fighters.length; index += 1) {
    const fighter = world.fighters[index];
    if (!match(fighter, mode, low, high)) {
      continue;
    }
    hits.push(fighter.fid);
  }
  hits.sort(compareIds);
  return hits;
}

function scan(world, mode, low, high) {
  const ids = collect(world, mode, low, high);
  if (ids.length === 0) {
    return "OK QUERY 0";
  }
  const count = ids.length;
  return "OK QUERY " + count + " " + ids.join(" ");
}

module.exports = { MODE_ALL, MODE_ALIVE, MODE_DEAD, MODE_HP, knownMode, compareIds, match, collect, scan };
