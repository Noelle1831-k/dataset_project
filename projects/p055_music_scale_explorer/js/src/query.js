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

function listKeyCompare(left, right) {
  const leftCount = left.degreeCount();
  const rightCount = right.degreeCount();
  if (leftCount !== rightCount) {
    return leftCount - rightCount;
  }
  const byName = compareText(left.name, right.name);
  if (byName !== 0) {
    return byName;
  }
  return compareText(left.id, right.id);
}

function collectRange(store, low, high) {
  const picked = [];
  for (const scale of store.allScales()) {
    const count = scale.degreeCount();
    if (count < low) {
      continue;
    }
    if (count > high) {
      continue;
    }
    picked.push(scale);
  }
  return picked;
}

function listScales(store, low, high) {
  const picked = collectRange(store, low, high);
  picked.sort(listKeyCompare);
  const lines = [];
  for (const scale of picked) {
    lines.push(
      "SCALE " +
        scale.id +
        " " +
        scale.name +
        " " +
        String(scale.root) +
        " " +
        String(scale.degreeCount()) +
        " " +
        String(scale.span()) +
        " " +
        String(scale.plays)
    );
  }
  lines.push("END " + String(picked.length));
  return { count: picked.length, lines };
}

function findByName(store, name) {
  const hits = [];
  for (const scale of store.allScales()) {
    if (scale.name === name) {
      hits.push(scale);
    }
  }
  return hits;
}

module.exports = { listScales, collectRange, findByName, compareText };
