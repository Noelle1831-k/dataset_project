"use strict";

// Undo journal: snapshot records, logical clock and replay.

const CAPACITY = 4096;

const OP_ADD = "ADD";
const OP_LOG = "LOG";
const OP_DONE = "DONE";
const OP_REMOVE = "REMOVE";

function createJournal() {
  const records = [];
  let now = 0;
  let replays = 0;

  function size() {
    return records.length;
  }

  function isFull() {
    return records.length >= CAPACITY;
  }

  function push(kind, tid, snapshot) {
    const previous = now;
    now += 1;
    records.push({ kind, tid, snapshot, previous });
    return now;
  }

  function rollback(registry, steps) {
    let applied = 0;
    while (applied < steps && records.length > 0) {
      const record = records.pop();
      if (record.kind === OP_ADD) {
        registry.remove(record.tid);
      } else {
        registry.restore(record.tid, record.snapshot);
      }
      now = record.previous;
      applied += 1;
      replays += 1;
    }
    return applied;
  }

  function recordKinds() {
    const kinds = { ADD: 0, LOG: 0, DONE: 0, REMOVE: 0 };
    for (const record of records) kinds[record.kind] += 1;
    return kinds;
  }

  function clock() {
    return now;
  }

  function replayCount() {
    return replays;
  }

  return { size, isFull, push, rollback, recordKinds, clock, replayCount };
}

module.exports = { CAPACITY, OP_ADD, OP_LOG, OP_DONE, OP_REMOVE, createJournal };
