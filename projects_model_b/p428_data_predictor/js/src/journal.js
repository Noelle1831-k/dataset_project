"use strict";

const MAX_ENTRIES = 64;

function createJournal() {
  const entries = [];
  let replays = 0;

  function push(ident, action, dataset) {
    entries.push({
      ident,
      action,
      snapshot: {
        ident: dataset.ident,
        target: dataset.target,
        k: dataset.k,
        rows: dataset.rows.map((row) => ({
          feats: row.feats.slice(),
          label: row.label,
          index: row.index,
        })),
        trained: dataset.trained,
        maeBp: dataset.maeBp,
        exact: dataset.exact,
        hasEval: dataset.hasEval,
      },
      rows: dataset.rows.length,
    });
    if (entries.length > MAX_ENTRIES) entries.shift();
  }

  function pop(ident) {
    for (let pos = entries.length - 1; pos >= 0; pos -= 1) {
      if (entries[pos].ident === ident) {
        const entry = entries[pos];
        entries.splice(pos, 1);
        replays += 1;
        return entry;
      }
    }
    return null;
  }

  function depth(ident) {
    return entries.filter((entry) => entry.ident === ident).length;
  }

  function total() {
    return entries.length;
  }

  function latestAction(ident) {
    for (let pos = entries.length - 1; pos >= 0; pos -= 1) {
      if (entries[pos].ident === ident) return entries[pos].action;
    }
    return null;
  }

  function clear() {
    entries.length = 0;
  }

  return { push, pop, depth, total, latestAction, clear, replays: () => replays };
}

module.exports = { createJournal, MAX_ENTRIES };
