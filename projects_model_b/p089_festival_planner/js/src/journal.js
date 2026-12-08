"use strict";

const { cloneRegistry, restoreRegistry } = require("./registry");
const { ProtocolError } = require("./lexer");

const MAX_SNAPSHOTS = 1024;
const MAX_ENTRIES = 4096;

function createJournal() {
  return { snapshots: [], entries: [] };
}

function resetJournal(journal) {
  journal.snapshots = [];
  journal.entries = [];
}

function captureSnapshot(journal, registry) {
  if (journal.snapshots.length >= MAX_SNAPSHOTS) {
    throw new ProtocolError("LIMIT");
  }
  journal.snapshots.push(cloneRegistry(registry));
}

function recordEntry(journal, action, detail) {
  if (journal.entries.length >= MAX_ENTRIES) {
    journal.entries.shift();
  }
  const seq = journal.entries.length
    ? journal.entries[journal.entries.length - 1].seq + 1
    : 1;
  journal.entries.push({ seq, action, detail });
}

function rollbackJournal(journal, registry, steps) {
  if (steps < 1 || steps > journal.snapshots.length) {
    throw new ProtocolError("ROLLBACK");
  }
  const target = journal.snapshots[journal.snapshots.length - steps];
  journal.snapshots.splice(journal.snapshots.length - steps, steps);
  restoreRegistry(registry, target);
}

function renderEntries(journal, limit) {
  const chosen = journal.entries.slice(Math.max(0, journal.entries.length - limit));
  const lines = [`JOURNAL entries=${journal.entries.length}`];
  for (const entry of chosen) {
    lines.push(`LOG seq=${entry.seq} action=${entry.action} detail=${entry.detail}`);
  }
  return lines;
}

module.exports = { createJournal, resetJournal, captureSnapshot, recordEntry, rollbackJournal, renderEntries };
