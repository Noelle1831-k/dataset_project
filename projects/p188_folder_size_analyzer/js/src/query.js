"use strict";

const ranking = require("./ranking");
const store = require("./store");

function rangeScan(state, low, high) {
  const rows = [];
  for (const folder of state.folders) {
    if (low <= folder.size && folder.size <= high) {
      rows.push([folder, store.folderPath(state, folder)]);
    }
  }
  rows.sort((left, right) => {
    if (left[0].size !== right[0].size) {
      return right[0].size - left[0].size;
    }
    return left[1] < right[1] ? -1 : left[1] > right[1] ? 1 : 0;
  });
  return rows;
}

function statReport(state, fid) {
  const folder = store.findFolder(state, fid);
  if (folder === null) {
    return null;
  }
  const totals = ranking.subtreeTotals(state);
  const below = store.descendantRows(state, fid);
  return {
    id: fid,
    path: store.folderPath(state, folder),
    own: folder.size,
    files: folder.files,
    total: totals.get(fid)[0],
    totalFiles: totals.get(fid)[1],
    depth: store.folderDepth(state, folder),
    children: store.childCount(state, fid),
    descendants: below.length,
  };
}

module.exports = { rangeScan, statReport };
