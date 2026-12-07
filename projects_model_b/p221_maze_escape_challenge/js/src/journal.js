"use strict";

function createJournal() {
  const stacks = new Map();
  let records = 0;

  function record(runId, saved) {
    if (!stacks.has(runId)) {
      stacks.set(runId, []);
    }
    stacks.get(runId).push({ ...saved });
    records += 1;
  }

  function depth(runId) {
    const stack = stacks.get(runId);
    return stack === undefined ? 0 : stack.length;
  }

  function canRevert(runId, count) {
    return count >= 1 && depth(runId) >= count;
  }

  function revert(runId, count) {
    const stack = stacks.get(runId) || [];
    const replayed = [];
    for (let index = 0; index < count; index += 1) {
      replayed.push(stack.pop());
    }
    return replayed;
  }

  function totalRecords() {
    return records;
  }

  return { record, depth, canRevert, revert, totalRecords };
}

module.exports = { createJournal };
