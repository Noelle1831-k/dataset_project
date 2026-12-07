"use strict";

const { decodeSnapshot } = require("./domain");

function createJournal() {
  const entries = [];

  function record(snapshot) {
    entries.push(snapshot);
  }

  function depth() {
    return entries.length;
  }

  function replay(steps) {
    if (entries.length === 0) {
      return null;
    }
    let applied = 0;
    let state = null;
    while (applied < steps && entries.length > 0) {
      const snapshot = decodeSnapshot(entries.pop());
      state = { version: snapshot.version, docs: snapshot.docs };
      applied += 1;
    }
    return { applied: applied, state: state };
  }

  return { record: record, depth: depth, replay: replay };
}

module.exports = { createJournal };
