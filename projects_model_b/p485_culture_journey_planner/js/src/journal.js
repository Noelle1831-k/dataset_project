"use strict";
function createJournal(registry) {
  const history = [registry.snapshot()];
  function record() {
    history.push(registry.snapshot());
  }
  function depth() {
    return history.length - 1;
  }
  function at(index) {
    return index >= 0 && index < history.length ? history[index] : null;
  }
  function latest() {
    return history.length > 0 ? history[history.length - 1] : null;
  }
  function rollback(steps) {
    if (steps < 0 || steps > depth()) {
      return null;
    }
    const keep = history.length - steps;
    registry.restore(history[keep - 1]);
    history.length = keep;
    return registry.size();
  }
  return { record, depth, at, latest, rollback };
}
module.exports = { createJournal };
