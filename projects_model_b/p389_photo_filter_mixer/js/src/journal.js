"use strict";

const { cloneFilter, cloneImage } = require("./domain");

const MAX_HISTORY = 4096;

function createJournal(registry) {
  const entries = [];

  function size() {
    return entries.length;
  }

  function recordFilter(filterId) {
    if (entries.length >= MAX_HISTORY) {
      return false;
    }
    const current = registry.getFilter(filterId);
    entries.push({
      kind: "filter",
      key: filterId,
      existed: current !== undefined,
      payload: current === undefined ? null : cloneFilter(current),
    });
    return true;
  }

  function recordImage(imageId) {
    if (entries.length >= MAX_HISTORY) {
      return false;
    }
    const current = registry.getImage(imageId);
    entries.push({
      kind: "image",
      key: imageId,
      existed: current !== undefined,
      payload: current === undefined ? null : cloneImage(current),
    });
    return true;
  }

  function undoOne() {
    if (entries.length === 0) {
      return false;
    }
    const snapshot = entries.pop();
    if (snapshot.kind === "filter") {
      registry.dropFilter(snapshot.key);
      if (snapshot.existed && snapshot.payload !== null) {
        registry.putFilter(cloneFilter(snapshot.payload));
      }
    } else {
      registry.dropImage(snapshot.key);
      if (snapshot.existed && snapshot.payload !== null) {
        registry.putImage(cloneImage(snapshot.payload));
      }
    }
    return true;
  }

  function rollback(steps) {
    let undone = 0;
    while (undone < steps && undoOne()) {
      undone += 1;
    }
    return undone;
  }

  return { size, recordFilter, recordImage, rollback };
}

module.exports = { createJournal, MAX_HISTORY };
