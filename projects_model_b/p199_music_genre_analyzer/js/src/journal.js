"use strict";

function createJournal() {
  const entries = [];
  let applied = 0;

  function record(operation, id, prior) {
    entries.push({ operation, id, prior: prior === undefined ? null : prior });
    applied += 1;
  }

  function pop() {
    if (entries.length === 0) {
      return null;
    }
    return entries.pop();
  }

  function depth() {
    return entries.length;
  }

  function appliedCount() {
    return applied;
  }

  return { record, pop, depth, appliedCount };
}

module.exports = { createJournal };
