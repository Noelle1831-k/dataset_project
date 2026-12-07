"use strict";

function createJournal() {
  const events = [];
  const archived = [];
  let nextSeq = 1;

  function record(pid, kind, prev, slot) {
    const event = {
      seq: nextSeq,
      pid,
      kind,
      prev: prev === undefined ? null : prev,
      slot: slot === undefined ? -1 : slot,
    };
    nextSeq += 1;
    events.push(event);
    return event;
  }

  function lastFor(pid, steps) {
    const picked = [];
    for (let index = events.length - 1; index >= 0; index -= 1) {
      if (events[index].pid === pid) {
        picked.push(events[index]);
        if (picked.length === steps) break;
      }
    }
    return picked.reverse();
  }

  return {
    record,
    lastFor,
    size() {
      return events.length;
    },
    archivedCount() {
      return archived.length;
    },
    lastGlobal(steps) {
      const count = Math.min(steps, events.length);
      return count > 0 ? events.slice(events.length - count) : [];
    },
    drop(batch) {
      const doomed = new Set(batch);
      const kept = events.filter((event) => !doomed.has(event));
      for (const event of batch) archived.push(event);
      events.length = 0;
      for (const event of kept) events.push(event);
      return batch.length;
    },
    isEmpty() {
      return events.length === 0;
    },
  };
}

module.exports = { createJournal };
