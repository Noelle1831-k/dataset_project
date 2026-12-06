"use strict";

function compareRows(left, right) {
  if (left.score !== right.score) {
    return left.score > right.score ? -1 : 1;
  }
  if (left.spend !== right.spend) {
    return left.spend > right.spend ? -1 : 1;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function sortRows(rows) {
  let index = 1;
  while (index < rows.length) {
    const current = rows[index];
    let hole = index;
    while (hole > 0 && compareRows(rows[hole - 1], current) > 0) {
      rows[hole] = rows[hole - 1];
      hole -= 1;
    }
    rows[hole] = current;
    index += 1;
  }
  return rows;
}

function topVendors(store, limit, tier) {
  const rows = [];
  const ids = store.allIds();
  for (let index = 0; index < ids.length; index++) {
    const vendor = store.get(ids[index]);
    if (tier !== null && vendor.tier !== tier) {
      continue;
    }
    rows.push(vendor);
  }
  sortRows(rows);
  if (limit < rows.length) {
    return rows.slice(0, limit);
  }
  return rows;
}

module.exports = { compareRows, sortRows, topVendors };
