"use strict";

function compareRank(left, right) {
  if (left.size !== right.size) {
    return right.size - left.size;
  }
  if (left.name !== right.name) {
    if (left.name < right.name) {
      return -1;
    }
    return 1;
  }
  return left.id - right.id;
}

function topK(store, k) {
  const rows = store.snapshot();
  rows.sort(compareRank);
  const limit = k > rows.length ? rows.length : k;
  const selected = [];
  let index = 0;
  while (index < limit) {
    selected.push(rows[index]);
    index += 1;
  }
  return selected;
}

function better(left, right) {
  return compareRank(left, right) < 0;
}

function renderRanked(records) {
  const lines = [];
  let position = 1;
  for (let i = 0; i < records.length; i += 1) {
    const record = records[i];
    lines.push(`RANK ${position} ${record.id} ${record.name} ${record.size}`);
    position += 1;
  }
  return lines;
}

module.exports = { compareRank, topK, better, renderRanked };
