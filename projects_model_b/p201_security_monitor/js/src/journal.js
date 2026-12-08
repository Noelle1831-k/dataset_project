"use strict";

const { cloneFlow } = require("./domain");

function createJournal() {
  const entries = [];

  function record(action, id, snapshot) {
    const frames = snapshot.map((frame) => ({ id: frame.id, flow: cloneFlow(frame.flow) }));
    entries.push({ action, id, frames });
    return entries.length;
  }

  function depth() {
    return entries.length;
  }

  function isEmpty() {
    return entries.length === 0;
  }

  function rollback() {
    if (entries.length === 0) {
      return null;
    }
    return entries.pop();
  }

  function replayTargets() {
    return entries.slice().reverse().map((entry) => entry.id);
  }

  function clear() {
    entries.length = 0;
  }

  return { record, depth, isEmpty, rollback, replayTargets, clear };
}

module.exports = { createJournal };
