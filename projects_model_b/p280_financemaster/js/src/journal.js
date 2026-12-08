"use strict";

const { cloneCompany } = require("./domain");

function createJournal() {
  const snapshots = [];

  function record(company) {
    snapshots.push(cloneCompany(company));
    return snapshots.length;
  }

  function depth() {
    return snapshots.length;
  }

  function canUndo(n) {
    return n >= 1 && n <= snapshots.length;
  }

  function rollback(n) {
    if (!canUndo(n)) {
      return null;
    }
    const base = snapshots.length - n;
    const restored = cloneCompany(snapshots[base]);
    snapshots.length = base;
    return restored;
  }

  function auditSummary() {
    if (snapshots.length === 0) {
      return "JOURNAL empty";
    }
    return `JOURNAL depth=${snapshots.length} first=${snapshots[0].turn} last=${snapshots[snapshots.length - 1].turn}`;
  }

  return { snapshots, record, depth, canUndo, rollback, auditSummary };
}

module.exports = { createJournal };
