"use strict";

function compare(left, right) {
  const lp = left.points();
  const rp = right.points();
  if (lp !== rp) {
    return lp > rp ? -1 : 1;
  }
  if (left.goals !== right.goals) {
    return left.goals > right.goals ? -1 : 1;
  }
  if (left.team !== right.team) {
    return left.team < right.team ? -1 : 1;
  }
  if (left.gid !== right.gid) {
    return left.gid < right.gid ? -1 : 1;
  }
  return 0;
}

function sortRows(rows) {
  const ordered = rows.slice();
  ordered.sort(compare);
  return ordered;
}

function topK(rows, k) {
  if (k <= 0) {
    return [];
  }
  const source = sortRows(rows);
  const picked = [];
  let index = 0;
  while (index < source.length) {
    if (picked.length >= k) {
      break;
    }
    picked.push(source[index]);
    index += 1;
  }
  return picked;
}

function selectBest(rows) {
  let best = null;
  for (let i = 0; i < rows.length; i += 1) {
    if (best === null) {
      best = rows[i];
      continue;
    }
    if (compare(rows[i], best) < 0) {
      best = rows[i];
    }
  }
  return best;
}

function rankPositions(rows, limit) {
  const ranked = topK(rows, limit);
  const out = [];
  let pos = 0;
  for (let i = 0; i < ranked.length; i += 1) {
    pos += 1;
    out.push([pos, ranked[i]]);
  }
  return out;
}

function teamPoints(app) {
  const totals = {};
  const all = app.store.allGames();
  for (let i = 0; i < all.length; i += 1) {
    const game = all[i];
    const current = totals[game.team] === undefined ? 0 : totals[game.team];
    totals[game.team] = current + game.points();
  }
  return totals;
}

function leader(app) {
  const totals = teamPoints(app);
  const names = Object.keys(totals).sort();
  let bestName = null;
  let bestValue = -1;
  for (let i = 0; i < names.length; i += 1) {
    const value = totals[names[i]];
    if (value > bestValue) {
      bestValue = value;
      bestName = names[i];
    }
  }
  return bestName;
}

function mergeSorted(left, right) {
  const merged = [];
  let i = 0;
  let j = 0;
  while (i < left.length && j < right.length) {
    if (compare(left[i], right[j]) <= 0) {
      merged.push(left[i]);
      i += 1;
    } else {
      merged.push(right[j]);
      j += 1;
    }
  }
  while (i < left.length) {
    merged.push(left[i]);
    i += 1;
  }
  while (j < right.length) {
    merged.push(right[j]);
    j += 1;
  }
  return merged;
}

module.exports = { compare, sortRows, topK, selectBest, rankPositions, teamPoints, leader, mergeSorted };
