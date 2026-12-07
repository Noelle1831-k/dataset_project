"use strict";

const store = require("./store");

function record(state, entry) {
  state.history.push(entry);
  while (state.history.length > store.MAX_HISTORY) {
    state.history.shift();
  }
}

function popEntry(state) {
  if (state.history.length === 0) {
    return null;
  }
  return state.history.pop();
}

function undo(state) {
  const entry = popEntry(state);
  if (entry === null) {
    return ["ERR EMPTY"];
  }
  if (entry.kind === "ADD") {
    let removed = 0;
    for (const fid of entry.ids) {
      const folder = store.findFolder(state, fid);
      if (folder !== null) {
        store.removeFolder(state, folder);
        removed += 1;
      }
    }
    return ["OK UNDO ADD " + removed];
  }
  if (entry.kind === "UPD") {
    const folder = store.findFolder(state, entry.id);
    if (folder !== null) {
      folder.size = entry.size;
      folder.files = entry.files;
    }
    return ["OK UNDO UPD " + entry.id];
  }
  let restored = 0;
  for (const row of entry.records) {
    if (store.findFolder(state, row.id) === null) {
      store.insertFolder(state, { ...row });
      restored += 1;
    }
  }
  return ["OK UNDO DEL " + restored];
}

module.exports = { record, popEntry, undo };
