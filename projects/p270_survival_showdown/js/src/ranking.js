"use strict";

function compare(left, right) {
  if (left.bounty !== right.bounty) {
    return left.bounty > right.bounty ? -1 : 1;
  }
  if (left.hp !== right.hp) {
    return left.hp > right.hp ? -1 : 1;
  }
  if (left.eid < right.eid) {
    return -1;
  }
  if (left.eid > right.eid) {
    return 1;
  }
  return 0;
}

function rankEnemies(items) {
  return items.slice().sort(compare);
}

function bestEnemy(items) {
  let best;
  let index = 0;
  while (index < items.length) {
    if (best === undefined || compare(items[index], best) < 0) {
      best = items[index];
    }
    index += 1;
  }
  return best;
}

function topIds(items, k) {
  if (items.length === 0) {
    return "-";
  }
  const picked = rankEnemies(items);
  const stop = Math.min(k, picked.length);
  const names = [];
  for (let pos = 0; pos < stop; pos += 1) {
    names.push(picked[pos].eid);
  }
  return names.join(",");
}

function topBounty(items) {
  const best = bestEnemy(items);
  if (best === undefined) {
    return 0;
  }
  return best.bounty;
}

module.exports = { compare, rankEnemies, bestEnemy, topIds, topBounty };
