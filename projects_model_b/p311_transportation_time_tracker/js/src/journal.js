"use strict";

const domain = require("./domain");

function createJournal(capacity = 4096) {
  const records = [];

  function push(record) {
    if (records.length >= capacity) {
      records.shift();
    }
    records.push(record);
  }

  function recordAbsent(tid) {
    push({ tid, existed: false, trip: undefined });
  }

  function recordBefore(trip) {
    push({ tid: trip.tid, existed: true, trip: domain.cloneTrip(trip) });
  }

  function depth() {
    return records.length;
  }

  function rollback(registry, steps) {
    let restored = 0;
    while (records.length > 0 && restored < steps) {
      const record = records.pop();
      if (record.existed) {
        registry.put(record.trip);
      } else {
        registry.remove(record.tid);
      }
      restored += 1;
    }
    return restored;
  }

  function lastOperation() {
    if (records.length === 0) {
      return undefined;
    }
    return records[records.length - 1].tid;
  }

  return { recordAbsent, recordBefore, depth, rollback, lastOperation };
}

module.exports = { createJournal };
