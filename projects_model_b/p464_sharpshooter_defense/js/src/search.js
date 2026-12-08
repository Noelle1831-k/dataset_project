"use strict";

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function sniperComparator(sortKey) {
  return function compare(left, right) {
    if (sortKey === "id") {
      return compareText(left.ident, right.ident);
    }
    let primary = 0;
    if (sortKey === "score") {
      primary = right.score - left.score;
    } else if (sortKey === "kills") {
      primary = right.kills - left.kills;
    } else {
      primary = right.ammo - left.ammo;
    }
    return primary || compareText(left.ident, right.ident);
  };
}

function enemyComparator(sortKey) {
  return function compare(left, right) {
    if (sortKey === "id") {
      return compareText(left.ident, right.ident);
    }
    let primary = 0;
    if (sortKey === "hp") {
      primary = right.hp - left.hp;
    } else if (sortKey === "progress") {
      primary = right.progress - left.progress;
    } else {
      primary = right.lane - left.lane;
    }
    return primary || compareText(left.ident, right.ident);
  };
}

function filterSnipers(registry, lane, minimum, sortKey, limit) {
  const rows = [];
  for (const sniper of registry.snipers.values()) {
    if (lane !== 0 && sniper.lane !== lane) {
      continue;
    }
    if (sniper.score < minimum) {
      continue;
    }
    rows.push(sniper);
  }
  rows.sort(sniperComparator(sortKey));
  return rows.slice(0, limit);
}

function filterEnemies(registry, lane, minimum, sortKey, limit) {
  const rows = [];
  for (const enemy of registry.activeEnemies()) {
    if (lane !== 0 && enemy.lane !== lane) {
      continue;
    }
    if (enemy.hp < minimum) {
      continue;
    }
    rows.push(enemy);
  }
  rows.sort(enemyComparator(sortKey));
  return rows.slice(0, limit);
}

function rankSnipers(registry, limit) {
  const rows = [];
  for (const sniper of registry.snipers.values()) {
    rows.push(sniper);
  }
  rows.sort(function compare(left, right) {
    return (right.score - left.score) ||
      (right.kills - left.kills) ||
      compareText(left.ident, right.ident);
  });
  return rows.slice(0, limit);
}

module.exports = { filterSnipers, filterEnemies, rankSnipers };
