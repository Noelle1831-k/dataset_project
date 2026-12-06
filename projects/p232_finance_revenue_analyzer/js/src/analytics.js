"use strict";

const query = require("./query");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[middle];
  }
  const low = ordered[middle - 1];
  const high = ordered[middle];
  const carry = low % 2 === 1 && high % 2 === 1 ? 1 : 0;
  return Math.floor(low / 2) + Math.floor(high / 2) + carry;
}

function categoryTotals(store) {
  const sums = {};
  const counts = {};
  for (const sid of store.ids()) {
    const source = store.get(sid);
    if (source === null) {
      continue;
    }
    const category = source.category;
    if (sums[category] === undefined) {
      sums[category] = 0;
      counts[category] = 0;
    }
    sums[category] += source.total;
    counts[category] += 1;
  }
  const names = Object.keys(sums).sort((left, right) => query.compareId(left, right));
  const rows = [];
  for (const name of names) {
    rows.push([name, sums[name], counts[name]]);
  }
  return rows;
}

function bestCategory(store) {
  const rows = categoryTotals(store);
  let bestName = "";
  let bestSum = 0;
  for (const row of rows) {
    const name = row[0];
    const total = row[1];
    if (total > bestSum || (total === bestSum && (bestName === "" || name < bestName))) {
      bestName = name;
      bestSum = total;
    }
  }
  return [bestName, bestSum];
}

function statsLines(store) {
  const rows = query.gather(store, undefined);
  if (rows.length === 0) {
    return ["NONE"];
  }
  const size = rows.length;
  let total = 0;
  let target = 0;
  let over = 0;
  let under = 0;
  let met = 0;
  const values = [];
  for (const source of rows) {
    total += source.total;
    target += source.target;
    values.push(source.total);
    if (source.total > source.target) {
      over += 1;
    } else if (source.total < source.target) {
      under += 1;
    } else {
      met += 1;
    }
  }
  const lines = [
    `COUNT ${size}`,
    `TOTAL ${total}`,
    `TARGET ${target}`,
    `GAP ${total - target}`,
    `MEAN ${Math.floor(total / size)}`,
    `MEDIAN ${medianOf(values)}`,
    `OVER ${over}`,
    `UNDER ${under}`,
    `MET ${met}`,
  ];
  for (const row of categoryTotals(store)) {
    lines.push(`CAT ${row[0]} ${row[1]} ${row[2]}`);
  }
  const best = bestCategory(store);
  lines.push(`BEST ${best[0]} ${best[1]}`);
  return lines;
}

module.exports = { medianOf, categoryTotals, bestCategory, statsLines };
