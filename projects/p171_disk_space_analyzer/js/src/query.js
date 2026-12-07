"use strict";

const ranking = require("./ranking");

function matches(entry, folder, minKb) {
  if (entry.size < minKb) {
    return false;
  }
  if (folder === "*") {
    return true;
  }
  return entry.folder === folder;
}

function scan(store, folder, minKb) {
  const picked = [];
  for (const entry of store.live()) {
    if (matches(entry, folder, minKb)) {
      picked.push(entry);
    }
  }
  return ranking.sortEntries(picked);
}

function listRows(store, folder, minKb) {
  const rows = scan(store, folder, minKb);
  const lines = ["OK " + rows.length];
  for (const entry of rows) {
    lines.push(entry.eid + " " + entry.name + " " + entry.size + " " + entry.folder);
  }
  return lines;
}

module.exports = { matches, scan, listRows };
