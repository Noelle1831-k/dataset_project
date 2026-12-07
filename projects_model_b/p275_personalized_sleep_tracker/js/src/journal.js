"use strict";
const { ProtocolError } = require("./lexer");
function createJournal() {
  const snapshots = [];
  function capture(registry) {
    snapshots.push(registry.snapshot());
  }
  function rollback(registry, steps) {
    const target = registry.getVersion() - steps;
    if (target < 0 || target >= snapshots.length) throw new ProtocolError("ERR ROLLBACK");
    registry.restore(snapshots[target]);
    snapshots.length = target + 1;
    return target;
  }
  function depth() { return snapshots.length; }
  function size() { return snapshots.length; }
  function latest() { return snapshots.length === 0 ? null : snapshots[snapshots.length - 1]; }
  return { capture, rollback, depth, size, latest };
}
module.exports = { createJournal };
