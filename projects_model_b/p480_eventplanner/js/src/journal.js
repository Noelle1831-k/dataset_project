"use strict";

const domain = require("./domain");

function createJournal(limit = domain.JOURNAL_LIMIT) {
  const frames = [];
  let totalRecords = 0;

  function record(snapshot) {
    frames.push(snapshot);
    while (frames.length > limit) {
      frames.shift();
    }
    totalRecords += 1;
  }

  function depth() {
    return frames.length;
  }

  function rollback(count, registry) {
    if (frames.length === 0) {
      return "ERR EMPTY";
    }
    if (count <= 0 || count > frames.length) {
      return "ERR RANGE";
    }
    let snapshot = null;
    for (let index = 0; index < count; index += 1) {
      snapshot = frames.pop();
    }
    registry.restore(snapshot);
    registry.noteRollback();
    return null;
  }

  function records() {
    return totalRecords;
  }

  return { record, depth, rollback, records };
}

module.exports = { createJournal };
