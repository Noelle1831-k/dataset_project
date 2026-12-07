"use strict";

function sortKey(a, b) {
  if (a.size !== b.size) {
    return b.size - a.size;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function sortRecords(records) {
  return records.slice().sort(sortKey);
}

function topK(store, k) {
  const ordered = sortRecords(store.allRecords());
  if (k < ordered.length) {
    return ordered.slice(0, k);
  }
  return ordered;
}

function topLines(store, k) {
  const selected = topK(store, k);
  const lines = ["OK " + selected.length];
  for (const record of selected) {
    lines.push(record.id + " " + record.size + " " + record.path);
  }
  return lines;
}

function rankOf(store, fid) {
  const ordered = sortRecords(store.allRecords());
  let position = 1;
  for (const record of ordered) {
    if (record.id === fid) {
      return position;
    }
    position += 1;
  }
  return 0;
}

module.exports = { sortKey, sortRecords, topK, topLines, rankOf };
