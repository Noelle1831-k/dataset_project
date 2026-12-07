"use strict";

function createJournal() {
  const history = [];

  function capture(registry) {
    history.push(registry.snapshot());
  }

  function size() {
    return history.length;
  }

  function rollback(registry, count) {
    if (count < 0 || count > history.length) {
      return false;
    }
    const target = history.length - count;
    if (count > 0) {
      registry.restore(history[target]);
      history.splice(target, count);
    }
    return true;
  }

  return { capture, size, rollback };
}

module.exports = { createJournal };
