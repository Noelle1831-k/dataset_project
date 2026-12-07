"use strict";

function createJournal() {
  const changes = [];

  function record(path, existed, prior) {
    changes.push({ path, existed, prior });
  }

  function replay(registry, steps) {
    let restored = 0;
    while (restored < steps && changes.length > 0) {
      const change = changes.pop();
      if (change.existed) {
        registry.put(change.prior);
      } else {
        registry.remove(change.path);
      }
      restored += 1;
    }
    return restored;
  }

  function depth() {
    return changes.length;
  }

  return { record, replay, depth };
}

module.exports = { createJournal };
