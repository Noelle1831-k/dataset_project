"use strict";

const MAX_DEPTH = 4096;

function createJournal(limit) {
  const cap = limit === undefined ? MAX_DEPTH : limit;
  const records = [];
  const stats = { pushed: 0, rollbacks: 0 };

  function record(tag, snapshot) {
    if (records.length >= cap) records.shift();
    records.push({ tag: tag, snapshot: snapshot });
    stats.pushed += 1;
  }

  function depth() {
    return records.length;
  }

  function canRollback(steps) {
    return steps >= 1 && steps <= records.length;
  }

  function rollback(steps) {
    let target = null;
    let count = 0;
    while (count < steps && records.length > 0) {
      const entry = records.pop();
      target = entry.snapshot;
      count += 1;
    }
    stats.rollbacks += 1;
    return { count: count, snapshot: target };
  }

  function lastTag() {
    if (records.length === 0) return "-";
    return records[records.length - 1].tag;
  }

  function summary() {
    return { depth: depth(), pushed: stats.pushed, rollbacks: stats.rollbacks, last: lastTag() };
  }

  return { record, depth, canRollback, rollback, lastTag, summary };
}

module.exports = { createJournal };
