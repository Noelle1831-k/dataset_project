"use strict";

const { MAX_BORDER, EngineError, createCanvas, createPlacement, validateRotation, fitsCanvas } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createOperationEngine(repository, journal) {
  const registry = repository || createRegistry();
  const log = journal || createJournal();

  function create(canvasId, width, height, background) {
    const canvas = createCanvas(canvasId, width, height, background);
    return registry.addCanvas(canvas);
  }

  function place(canvasId, imageId, x, y, w, h) {
    const canvas = registry.resolveCanvas(canvasId);
    const placement = createPlacement(canvas, imageId, x, y, w, h);
    if (canvas.placements.has(imageId)) {
      throw new EngineError("DUP");
    }
    log.record(canvas);
    return registry.addImage(canvas, placement);
  }

  function adjust(canvasId, imageId, field, value) {
    const canvas = registry.resolveCanvas(canvasId);
    const placement = registry.resolveImage(canvas, imageId);
    let x = placement.x;
    let y = placement.y;
    let w = placement.w;
    let h = placement.h;
    if (field === "rotation") {
      validateRotation(value);
    } else if (field === "border") {
      if (value > MAX_BORDER) {
        throw new EngineError("RANGE");
      }
    } else if (field === "x" || field === "y" || field === "w" || field === "h") {
      if (field === "x") {
        x = value;
      } else if (field === "y") {
        y = value;
      } else if (field === "w") {
        w = value;
      } else {
        h = value;
      }
      if (!fitsCanvas(canvas, x, y, w, h)) {
        throw new EngineError("RANGE");
      }
    } else {
      throw new EngineError("ARG");
    }
    log.record(canvas);
    if (field === "rotation") {
      placement.rotation = value;
    } else if (field === "border") {
      placement.border = value;
    } else {
      placement[field] = value;
    }
    return { field, value };
  }

  function remove(canvasId, imageId) {
    const canvas = registry.resolveCanvas(canvasId);
    registry.resolveImage(canvas, imageId);
    log.record(canvas);
    return registry.dropImage(canvas, imageId);
  }

  function rollback(canvasId, steps) {
    const canvas = registry.resolveCanvas(canvasId);
    return log.rollback(canvas, steps);
  }

  return { repository: registry, journal: log, create, place, adjust, remove, rollback };
}

module.exports = { createOperationEngine };
