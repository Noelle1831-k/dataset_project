"use strict";

const { DomainError, ERR } = require("./domain");
const { cloneTask } = require("./domain");

const MAX_VERSIONS = 768;

function createJournal() {
  const snapshots = [[]];

  function version() {
    return snapshots.length - 1;
  }

  function canRecord() {
    return snapshots.length < MAX_VERSIONS;
  }

  function record(tasks) {
    if (!canRecord()) throw new DomainError(ERR.LIMIT);
    snapshots.push(tasks.map(cloneTask));
    return snapshots.length - 1;
  }

  function restore(target) {
    if (!Number.isInteger(target) || target < 0 || target >= snapshots.length) {
      throw new DomainError(ERR.ARG);
    }
    return snapshots[target].map(cloneTask);
  }

  return { version, canRecord, record, restore };
}

module.exports = { MAX_VERSIONS, createJournal };
