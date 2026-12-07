"use strict";

// Deterministic multi-key ranking: spend descending, then name ascending.

function compareRows(a, b) {
  if (a.spend !== b.spend) {
    return b.spend - a.spend;
  }
  if (a.name < b.name) {
    return -1;
  }
  if (a.name > b.name) {
    return 1;
  }
  return 0;
}

function sortRows(rows) {
  const out = rows.slice();
  out.sort(compareRows);
  return out;
}

function topK(rows, k) {
  const ordered = sortRows(rows);
  if (k <= 0) {
    return [];
  }
  if (k >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, k);
}

function categoryRank(totals, budgets, k) {
  const rows = [];
  for (const name of totals.keys()) {
    const spend = totals.get(name);
    let budget = 0;
    if (budgets.has(name)) {
      budget = budgets.get(name);
    }
    rows.push({ name, spend, budget, delta: budget - spend });
  }
  for (const name of budgets.keys()) {
    if (totals.has(name)) {
      continue;
    }
    const budget = budgets.get(name);
    rows.push({ name, spend: 0, budget, delta: budget });
  }
  return topK(rows, k);
}

function bestCategory(rows) {
  if (rows.length === 0) {
    return null;
  }
  let best = rows[0];
  for (const row of rows) {
    if (row.spend > best.spend) {
      best = row;
    } else if (row.spend === best.spend && row.name < best.name) {
      best = row;
    }
  }
  return best;
}

function worstDelta(rows) {
  if (rows.length === 0) {
    return null;
  }
  let worst = rows[0];
  for (const row of rows) {
    if (row.delta < worst.delta) {
      worst = row;
    } else if (row.delta === worst.delta && row.name < worst.name) {
      worst = row;
    }
  }
  return worst;
}

function insertionSortRows(rows) {
  const out = [];
  for (const row of rows) {
    let pos = out.length;
    let j = 0;
    while (j < out.length) {
      if (out[j].spend < row.spend) {
        pos = j;
        break;
      }
      if (out[j].spend === row.spend && out[j].name > row.name) {
        pos = j;
        break;
      }
      j += 1;
    }
    out.splice(pos, 0, row);
  }
  return out;
}

module.exports = {
  compareRows,
  sortRows,
  topK,
  categoryRank,
  bestCategory,
  worstDelta,
  insertionSortRows,
};
