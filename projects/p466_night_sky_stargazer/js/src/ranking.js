"use strict";

const RANK_KEYS = ["mag", "ra", "dec"];

function keyValue(star, key) {
  if (key === "mag") {
    return star.mag;
  }
  if (key === "ra") {
    return star.ra;
  }
  return star.dec;
}

function sortByKey(rows, key) {
  const ordered = rows.slice();
  ordered.sort((a, b) => {
    const left = keyValue(a, key);
    const right = keyValue(b, key);
    if (left !== right) {
      return right - left;
    }
    if (a.sid < b.sid) {
      return -1;
    }
    if (a.sid > b.sid) {
      return 1;
    }
    return 0;
  });
  return ordered;
}

function topK(store, k, key) {
  if (k < 0) {
    return [];
  }
  const rows = sortByKey(Array.from(store.stars.values()), key);
  if (k === 0) {
    return [];
  }
  if (k >= rows.length) {
    return rows;
  }
  return rows.slice(0, k);
}

function keyLimit(key) {
  if (key === "mag") {
    return 10000;
  }
  if (key === "ra") {
    return 360000;
  }
  return 90000;
}

module.exports = {
  RANK_KEYS: RANK_KEYS,
  keyValue: keyValue,
  sortByKey: sortByKey,
  topK: topK,
  keyLimit: keyLimit,
};
