"use strict";

const { encodeRow } = require("./domain");

function createJournal() {
  const stacks = Object.create(null);
  let records = 0;

  function stackFor(datasetId) {
    if (!stacks[datasetId]) stacks[datasetId] = [];
    return stacks[datasetId];
  }

  function record(datasetId, rowId, existed, oldValues) {
    const entry = { rowId, existed, oldValues: oldValues.slice() };
    stackFor(datasetId).push(entry);
    records += 1;
    return entry;
  }

  function count(datasetId) {
    const stack = stacks[datasetId];
    return stack ? stack.length : 0;
  }

  function undo(dataset, steps) {
    const stack = stackFor(dataset.ident);
    let applied = 0;
    while (applied < steps && stack.length > 0) {
      const entry = stack.pop();
      records -= 1;
      if (entry.existed) {
        dataset.rows[entry.rowId] = entry.oldValues.slice();
      } else {
        delete dataset.rows[entry.rowId];
      }
      applied += 1;
    }
    return applied;
  }

  function describe(datasetId) {
    return `journal=${datasetId} entries=${count(datasetId)}`;
  }

  function renderEntry(datasetId, index) {
    const stack = stacks[datasetId] || [];
    if (index < 0 || index >= stack.length) return null;
    const entry = stack[index];
    return `${entry.rowId} existed=${entry.existed ? 1 : 0} old=${encodeRow(entry.oldValues)}`;
  }

  return { record, count, undo, describe, renderEntry, get records() { return records; } };
}

module.exports = { createJournal };
