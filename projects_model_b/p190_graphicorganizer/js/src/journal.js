// Transaction history snapshots and rollback replay.
const { CliError, decodeInt } = require("./lexer");

function parseRollback(fields) {
  const keys = Object.keys(fields);
  if (keys.length === 0) return 1;
  if (keys.length !== 1 || keys[0] !== "steps") throw new CliError("ARG");
  return decodeInt(fields.steps, 1, 64);
}

function createJournal() {
  let snapshots = [];

  function record(registry) {
    snapshots.push(registry.snapshot());
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > snapshots.length) throw new CliError("EMPTY");
    for (let index = 0; index < steps; index += 1) {
      registry.restore(snapshots.pop());
    }
    return { applied: steps, depth: snapshots.length };
  }

  function depth() {
    return snapshots.length;
  }

  function clear() {
    snapshots = [];
  }

  return { record, rollback, depth, clear };
}

module.exports = { createJournal, parseRollback };
