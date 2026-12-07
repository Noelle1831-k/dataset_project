/* Bounded snapshot history with deterministic rollback replay. */
const CAPACITY = 256;

function createJournal() {
  const entries = [];

  function capture(snapshot) {
    entries.push(snapshot);
    if (entries.length > CAPACITY) entries.shift();
  }

  function depth() {
    return entries.length;
  }

  function rollback(steps, registry) {
    if (steps < 1 || steps > entries.length) return null;
    const index = entries.length - steps;
    const snapshot = entries[index];
    entries.splice(index, entries.length - index);
    registry.restore(snapshot);
    return snapshot.length;
  }

  function reset() {
    entries.length = 0;
  }

  return { capture, depth, rollback, reset };
}

module.exports = { createJournal };
