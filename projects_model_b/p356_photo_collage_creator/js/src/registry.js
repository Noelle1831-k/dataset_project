"use strict";

const { EngineError } = require("./domain");

function createRegistry() {
  const canvases = new Map();

  function addCanvas(canvas) {
    if (canvases.has(canvas.canvasId)) {
      throw new EngineError("DUP");
    }
    canvases.set(canvas.canvasId, canvas);
    return canvas;
  }

  function resolveCanvas(canvasId) {
    const found = canvases.get(canvasId);
    if (found === undefined) {
      throw new EngineError("NOT_FOUND");
    }
    return found;
  }

  function resolveImage(canvas, imageId) {
    const found = canvas.placements.get(imageId);
    if (found === undefined) {
      throw new EngineError("NOT_FOUND");
    }
    return found;
  }

  function addImage(canvas, placement) {
    if (canvas.placements.has(placement.imageId)) {
      throw new EngineError("DUP");
    }
    canvas.placements.set(placement.imageId, placement);
    return placement;
  }

  function dropImage(canvas, imageId) {
    const placement = resolveImage(canvas, imageId);
    canvas.placements.delete(imageId);
    return placement;
  }

  function totalImages() {
    let total = 0;
    for (const canvas of canvases.values()) {
      total += canvas.placements.size;
    }
    return total;
  }

  return {
    addCanvas,
    resolveCanvas,
    resolveImage,
    addImage,
    dropImage,
    totalImages,
    canvases,
  };
}

module.exports = { createRegistry };
