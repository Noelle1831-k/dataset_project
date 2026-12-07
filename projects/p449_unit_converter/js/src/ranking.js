"use strict";

const DIM_ORDER = { length: 0, mass: 1, volume: 2, temp: 3, time: 4 };

function dimRank(dim) {
  const rank = DIM_ORDER[dim];
  if (rank === undefined) {
    return 99;
  }
  return rank;
}

function compareUnits(left, right) {
  const ra = dimRank(left.dim);
  const rb = dimRank(right.dim);
  if (ra !== rb) {
    return ra < rb ? -1 : 1;
  }
  if (left.factor !== right.factor) {
    return left.factor < right.factor ? -1 : 1;
  }
  if (left.name === right.name) {
    return 0;
  }
  return left.name < right.name ? -1 : 1;
}

function sortUnits(records) {
  const arr = records.slice();
  const n = arr.length;
  let i = 1;
  while (i < n) {
    const cur = arr[i];
    let j = i - 1;
    while (j >= 0 && compareUnits(arr[j], cur) > 0) {
      arr[j + 1] = arr[j];
      j -= 1;
    }
    arr[j + 1] = cur;
    i += 1;
  }
  return arr;
}

function topFactors(records, k) {
  const ordered = sortUnits(records);
  const picked = [];
  let index = 0;
  while (index < ordered.length && picked.length < k) {
    picked.push(ordered[index]);
    index += 1;
  }
  return picked;
}

function extremes(records) {
  if (records.length === 0) {
    return [0, 0];
  }
  let low = records[0].factor;
  let high = records[0].factor;
  for (const rec of records) {
    if (rec.factor < low) {
      low = rec.factor;
    } else if (rec.factor > high) {
      high = rec.factor;
    }
  }
  return [low, high];
}

function scaledDiv(num, den) {
  if (den <= 0) {
    return null;
  }
  if (num >= 0) {
    return Math.floor(num / den);
  }
  return -Math.floor(-num / den);
}

module.exports = { dimRank, compareUnits, sortUnits, topFactors, extremes, scaledDiv };
