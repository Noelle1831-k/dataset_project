// LIFO journal of inverse mutation patches.
const { fromSnapshot } = require("./domain");

function createJournal() {
  const entries = [];

  function record(operation, ident, before) {
    entries.push({ operation, ident, before });
  }

  function depth() {
    return entries.length;
  }

  function undoOne(registry) {
    if (entries.length === 0) return null;
    const entry = entries.pop();
    if (entry.operation === "register") {
      registry.remove(entry.ident);
    } else if (entry.operation === "update" || entry.operation === "remove") {
      registry.put(fromSnapshot(entry.before));
    }
    return entry.operation;
  }

  function rollback(registry, steps) {
    let reverted = 0;
    while (reverted < steps && entries.length > 0) {
      undoOne(registry);
      reverted += 1;
    }
    return reverted;
  }

  return { record, depth, undoOne, rollback };
}

module.exports = { createJournal };
