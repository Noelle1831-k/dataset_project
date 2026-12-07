"use strict";

const store = require("./store");

function subtreeTotals(state) {
  const totals = new Map();
  for (const folder of state.folders) {
    totals.set(folder.id, [folder.size, folder.files]);
  }
  const ordered = state.folders
    .slice()
    .sort((left, right) => store.folderDepth(state, right) - store.folderDepth(state, left));
  for (const folder of ordered) {
    const parent = folder.parent;
    if (parent !== 0 && totals.has(parent)) {
      const mine = totals.get(folder.id);
      const up = totals.get(parent);
      up[0] += mine[0];
      up[1] += mine[1];
    }
  }
  return totals;
}

function ranked(state) {
  const totals = subtreeTotals(state);
  const rows = [];
  for (const folder of state.folders) {
    const part = totals.get(folder.id);
    rows.push([folder, part[0], part[1], store.folderPath(state, folder)]);
  }
  rows.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    return left[3] < right[3] ? -1 : left[3] > right[3] ? 1 : 0;
  });
  return rows;
}

function topK(state, count) {
  const rows = ranked(state);
  if (count < rows.length) {
    return rows.slice(0, count);
  }
  return rows;
}

module.exports = { subtreeTotals, ranked, topK };
