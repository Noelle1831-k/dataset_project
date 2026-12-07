"use strict";

const { DomainError } = require("./domain");

function createJournal(capacity = 1000) {
  const changes = [];
  function record(action, songId, before) {
    changes.push({ action, songId, before, at: changes.length });
    while (changes.length > capacity) changes.shift();
  }
  function remaining() {
    return changes.length;
  }
  function replay(registry, steps) {
    if (steps < 1 || steps > changes.length) throw new DomainError("ROLLBACK_RANGE");
    for (let index = 0; index < steps; index += 1) {
      const event = changes.pop();
      if (event.action === "REGISTER") {
        registry.remove(event.songId);
      } else if (event.action === "REMOVE" || event.action === "UPDATE") {
        registry.put(event.before);
      } else {
        throw new DomainError("JOURNAL_CORRUPT");
      }
    }
    return steps;
  }
  function clear() {
    changes.length = 0;
  }
  return { record, remaining, replay, clear };
}

module.exports = { createJournal };
