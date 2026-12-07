"use strict";

const { EngineError, clonePlacement } = require("./domain");

function createJournal() {
  function record(canvas) {
    const snapshot = [];
    const identifiers = Array.from(canvas.placements.keys()).sort();
    for (const imageId of identifiers) {
      snapshot.push(clonePlacement(canvas.placements.get(imageId)));
    }
    canvas.history.push(snapshot);
  }

  function depth(canvas) {
    return canvas.history.length;
  }

  function rollback(canvas, steps) {
    if (steps === 0) {
      throw new EngineError("ARG");
    }
    if (steps > canvas.history.length) {
      throw new EngineError("STATE");
    }
    const chosen = canvas.history[canvas.history.length - steps];
    const restored = new Map();
    for (const placement of chosen) {
      const copy = clonePlacement(placement);
      restored.set(copy.imageId, copy);
    }
    canvas.placements = restored;
    canvas.history.splice(canvas.history.length - steps, steps);
    return restored.size;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
