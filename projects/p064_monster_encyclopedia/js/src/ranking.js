"use strict";

const S = require("./store");

function compareKeys(left, right) {
  const span = Math.min(left.length, right.length);
  for (let index = 0; index < span; index += 1) {
    if (left[index] < right[index]) {
      return -1;
    }
    if (left[index] > right[index]) {
      return 1;
    }
  }
  return left.length - right.length;
}

function sortKey(mon, mode) {
  if (mode === "threat") {
    return [-S.threatScore(mon), mon.mid];
  }
  if (mode === "reward") {
    return [-mon.reward, mon.mid];
  }
  if (mode === "tier") {
    return [-mon.tier, -mon.reward, mon.mid];
  }
  if (mode === "name") {
    return [mon.name, mon.mid];
  }
  return [mon.mid];
}

function order(records, mode) {
  const pairs = [];
  for (let index = 0; index < records.length; index += 1) {
    const mon = records[index];
    pairs.push({ key: sortKey(mon, mode), mon: mon });
  }
  pairs.sort((left, right) => compareKeys(left.key, right.key));
  const result = [];
  let pos = 0;
  while (pos < pairs.length) {
    result.push(pairs[pos].mon);
    pos += 1;
  }
  return result;
}

function top(records, mode, limit) {
  const ordered = order(records, mode);
  if (limit <= 0 || limit >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, limit);
}

module.exports = {
  compareKeys: compareKeys,
  sortKey: sortKey,
  order: order,
  top: top,
};
