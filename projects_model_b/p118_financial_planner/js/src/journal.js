"use strict";

/** Factory for the append-only reversible journal. */
function createJournal(registry) {
  const records = [];

  function record(collection, key, snapshot) {
    const kept = snapshot === null || snapshot === undefined ? null : Object.assign({}, snapshot);
    records.push({ collection, key, snapshot: kept });
  }

  function depth() {
    return records.length;
  }

  function rollback(requested) {
    let undone = 0;
    while (undone < requested && records.length > 0) {
      const item = records.pop();
      registry.restore(item.collection, item.key, item.snapshot);
      undone += 1;
    }
    return undone;
  }

  return { record, depth, rollback, records };
}

module.exports = { createJournal };
