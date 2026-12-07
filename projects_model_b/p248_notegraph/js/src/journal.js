"use strict";

const { CliError } = require("./lexer");

const MAX_SNAPSHOTS = 1200;

function createJournal() {
  const snapshots = [];

  function remember(snapshot) {
    snapshots.push(snapshot);
    if (snapshots.length > MAX_SNAPSHOTS) {
      snapshots.shift();
    }
  }

  function available() {
    return snapshots.length;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > snapshots.length) {
      throw new CliError("BAD_ARG");
    }
    const target = snapshots.length - steps;
    const snapshot = snapshots[target];
    registry.restore(snapshot);
    snapshots.splice(target);
    return target;
  }

  return { snapshots, remember, available, rollback };
}

module.exports = { MAX_SNAPSHOTS, createJournal };
