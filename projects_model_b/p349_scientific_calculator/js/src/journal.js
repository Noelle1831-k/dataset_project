// Snapshot journal supporting deterministic multi-step undo.
class JournalError extends Error {
  constructor(code) {
    super(code);
    this.name = "JournalError";
    this.code = code;
  }
}

function createJournal() {
  const snapshots = [];
  let totalRollbacks = 0;

  function capture(registry) {
    snapshots.push(registry.exportState());
  }

  function depth() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    if (!Number.isInteger(steps) || steps <= 0 || steps > snapshots.length) {
      throw new JournalError("RANGE");
    }
    let restored = null;
    for (let i = 0; i < steps; i += 1) restored = snapshots.pop();
    if (restored !== null) registry.importState(restored);
    totalRollbacks += steps;
    return steps;
  }

  return {
    capture, depth, rollback,
    get totalRollbacks() { return totalRollbacks; },
  };
}

module.exports = { JournalError, createJournal };
