const { allItems } = require("./store");

function compareScoreRows(left, right) {
  if (left.score > right.score) {
    return -1;
  }
  if (left.score < right.score) {
    return 1;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function sortedRows(rows) {
  return rows.slice().sort(compareScoreRows);
}

function scoreOrder(store) {
  return sortedRows(allItems(store));
}

function rangeScan(store, lo, hi) {
  const rows = [];
  const items = allItems(store);
  for (let idx = 0; idx < items.length; idx += 1) {
    const item = items[idx];
    if (item.score < lo) {
      continue;
    }
    if (item.score > hi) {
      continue;
    }
    rows.push(item);
  }
  return sortedRows(rows);
}

function byCategory(store, cat) {
  const rows = [];
  const items = allItems(store);
  for (let idx = 0; idx < items.length; idx += 1) {
    if (items[idx].cat === cat) {
      rows.push(items[idx]);
    }
  }
  return sortedRows(rows);
}

function limitRows(rows, k) {
  const kept = [];
  let idx = 0;
  while (idx < rows.length && idx < k) {
    kept.push(rows[idx]);
    idx += 1;
  }
  return kept;
}

function matchCount(rows) {
  return rows.length;
}

function denseRank(rows, keyFn) {
  const ranks = [];
  let pos = 0;
  while (pos < rows.length) {
    if (pos === 0) {
      ranks.push(1);
    } else {
      const prev = rows[pos - 1];
      const cur = rows[pos];
      if (keyFn(cur) === keyFn(prev)) {
        ranks.push(ranks[pos - 1]);
      } else {
        ranks.push(pos + 1);
      }
    }
    pos += 1;
  }
  return ranks;
}

module.exports = {
  compareScoreRows,
  sortedRows,
  scoreOrder,
  rangeScan,
  byCategory,
  limitRows,
  matchCount,
  denseRank,
};
