"use strict";

function createJournal() {
  const entries = [];

  function push(recordId, before) {
    entries.push([recordId, before === null ? null : { ...before }]);
  }

  function size() {
    return entries.length;
  }

  function isEmpty() {
    return entries.length === 0;
  }

  function rollback(registry, steps) {
    for (let index = 0; index < steps; index += 1) {
      const [recordId, before] = entries.pop();
      if (before === null) {
        registry.discard(recordId);
      } else {
        registry.put({ ...before });
      }
    }
  }

  return { push, size, isEmpty, rollback };
}

module.exports = { createJournal };
