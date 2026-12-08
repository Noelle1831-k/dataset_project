// Transaction journal: snapshot recording and rollback replay.
const MAX_ENTRIES = 32;

function createJournal() {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function record(registry) {
    entries.push(registry.snapshot());
    while (entries.length > MAX_ENTRIES) {
      entries.shift();
    }
    return true;
  }

  function rollback(registry, steps) {
    let applied = 0;
    while (applied < steps && entries.length > 0) {
      registry.restore(entries.pop());
      applied += 1;
    }
    return applied;
  }

  return { depth, record, rollback };
}

module.exports = { createJournal, MAX_ENTRIES };
