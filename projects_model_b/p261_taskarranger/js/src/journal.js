"use strict";

const { CliError } = require("./lexer");

function createJournal() {
  const snapshots = [];

  function capture(repository) {
    snapshots.push(repository.snapshot());
  }

  function depth() {
    return snapshots.length;
  }

  function selectTarget(steps) {
    if (steps < 1 || steps > 64 || steps > snapshots.length) {
      throw new CliError("NO_HISTORY");
    }
    return snapshots[snapshots.length - steps];
  }

  function rollback(repository, steps) {
    const target = selectTarget(steps);
    snapshots.splice(snapshots.length - steps, steps);
    repository.restore(target);
    return target.length;
  }

  return { capture, depth, rollback };
}

module.exports = { createJournal };
