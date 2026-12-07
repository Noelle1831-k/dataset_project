"use strict";

function createJournal() {
  let entries = [];

  function record(eventId, snapshot) {
    entries.push({ event: eventId, snapshot });
  }

  function discard(eventId) {
    entries = entries.filter((entry) => entry.event !== eventId);
  }

  function rollback(registry, eventId, steps) {
    const selected = [];
    for (let index = entries.length - 1; index >= 0; index -= 1) {
      if (entries[index].event === eventId) {
        selected.push(index);
        if (selected.length === steps) break;
      }
    }
    if (selected.length === 0) return { code: "ERR EMPTY", count: 0 };
    const oldest = selected[selected.length - 1];
    const snapshot = entries[oldest].snapshot;
    if (snapshot === null) registry.remove(eventId);
    else registry.put(snapshot);
    const doomed = new Set(selected);
    entries = entries.filter((entry, index) => !doomed.has(index));
    return { code: null, count: selected.length };
  }

  return { record, discard, rollback };
}

module.exports = { createJournal };
