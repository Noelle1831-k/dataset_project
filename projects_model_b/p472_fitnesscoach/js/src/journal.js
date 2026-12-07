"use strict";
const registry = require("./registry");

const DEPTH = 16;

function createJournal() {
  return { entries: [] };
}

function pushSnapshot(journal, snapshot, label, step) {
  journal.entries.push({ snapshot, label, step });
  if (journal.entries.length > DEPTH) journal.entries.shift();
}

function popSnapshot(journal) {
  if (!journal.entries.length) return null;
  return journal.entries.pop();
}

function journalDepth(journal) {
  return journal.entries.length;
}

function restoreSnapshot(target, entry) {
  registry.replaceState(target, entry.snapshot);
}

module.exports = { DEPTH, createJournal, pushSnapshot, popSnapshot, journalDepth, restoreSnapshot };
