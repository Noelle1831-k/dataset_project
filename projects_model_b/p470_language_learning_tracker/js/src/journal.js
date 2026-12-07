"use strict";

const { cloneLearner } = require("./domain");

function createJournal() {
  const entries = [];

  function record(action, learnerId, before) {
    entries.push({ action, learnerId, before: cloneLearner(before) });
  }

  function depth() {
    return entries.length;
  }

  function replay(registry, steps) {
    let restored = 0;
    while (restored < steps && entries.length > 0) {
      const entry = entries.pop();
      if (entry.before === null) {
        if (registry.contains(entry.learnerId)) {
          registry.remove(entry.learnerId);
        }
      } else {
        registry.replace(cloneLearner(entry.before));
      }
      restored += 1;
    }
    return restored;
  }

  return { record, depth, replay };
}

module.exports = { createJournal };
