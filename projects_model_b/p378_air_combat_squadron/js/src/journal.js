// Bounded transaction journal factory with LIFO snapshot replay.
const { snapshotRegistry, restoreRegistry } = require("./registry");

function createJournal(limit = 32) {
  return { limit, snapshots: [], history: [], recorded: 0 };
}

function record(journal, repo, label) {
  const snapshot = snapshotRegistry(repo);
  snapshot.label = label;
  journal.snapshots.push(snapshot);
  journal.history.push(label);
  journal.recorded += 1;
  while (journal.snapshots.length > journal.limit) {
    journal.snapshots.shift();
    journal.history.shift();
  }
}

function rollback(journal, repo, steps) {
  if (steps < 1 || steps > journal.snapshots.length) {
    return { ok: false, code: "ROLLBACK" };
  }
  for (let index = 0; index < steps; index += 1) {
    const state = journal.snapshots.pop();
    journal.history.pop();
    restoreRegistry(repo, state);
    repo.rollbacks += 1;
  }
  journal.history.push(`ROLLBACK:${steps}`);
  return { ok: true, steps, units: repo.units.size, operations: repo.operations };
}

function depth(journal) {
  return journal.snapshots.length;
}

module.exports = { createJournal, record, rollback, depth };
