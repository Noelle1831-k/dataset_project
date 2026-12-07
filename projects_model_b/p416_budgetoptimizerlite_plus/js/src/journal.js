// Snapshot journal and bounded multi-step rollback.
const { ProtocolError } = require("./lexer");
const MAX_HISTORY = 64;

function createJournal() {
  const entries = [];
  let revision = 0;

  function capture(snapshot, label) {
    entries.push({ snapshot, revision, label });
    if (entries.length > MAX_HISTORY) entries.shift();
    revision += 1;
    return revision - 1;
  }

  function available() {
    return entries.length;
  }

  function rollback(repository, steps) {
    if (entries.length === 0) throw new ProtocolError("E_EMPTY", "rollback history");
    const restored = Math.min(steps, entries.length);
    const chosen = entries[entries.length - restored].snapshot;
    entries.splice(entries.length - restored, restored);
    repository.restore(chosen);
    revision += 1;
    return { restored, revision };
  }

  return { capture, available, rollback };
}

module.exports = { createJournal, MAX_HISTORY };
