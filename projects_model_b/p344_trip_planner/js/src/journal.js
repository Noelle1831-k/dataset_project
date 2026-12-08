"use strict";

function createJournal() {
  const entries = [];

  function record(before, after) {
    entries.push({ before, after });
  }

  function size() {
    return entries.length;
  }

  function rollback(registry, steps) {
    let done = 0;
    while (done < steps && entries.length > 0) {
      const entry = entries.pop();
      if (entry.before === null || entry.before === undefined) {
        registry.remove(entry.after.id);
      } else {
        registry.put(entry.before);
      }
      done += 1;
    }
    return done;
  }

  return { record, size, rollback };
}

module.exports = { createJournal };
