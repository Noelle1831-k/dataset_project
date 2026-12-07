"use strict";

const MAX_SIDE = 10000;
const MAX_BORDER = 64;
const MAX_COLOR = 16777215;
const ROTATIONS = [0, 90, 180, 270];

class EngineError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createCanvas(canvasId, width, height, background) {
  if (width < 1 || height < 1 || width > MAX_SIDE || height > MAX_SIDE) {
    throw new EngineError("RANGE");
  }
  if (background < 0 || background > MAX_COLOR) {
    throw new EngineError("RANGE");
  }
  return {
    canvasId,
    width,
    height,
    background,
    placements: new Map(),
    history: [],
  };
}

function fitsCanvas(canvas, x, y, w, h) {
  return x >= 0 && y >= 0 && w >= 1 && h >= 1 &&
    x + w <= canvas.width && y + h <= canvas.height;
}

function createPlacement(canvas, imageId, x, y, w, h) {
  if (!fitsCanvas(canvas, x, y, w, h)) {
    throw new EngineError("RANGE");
  }
  return { imageId, x, y, w, h, rotation: 0, border: 0 };
}

function validateRotation(value) {
  if (!ROTATIONS.includes(value)) {
    throw new EngineError("ARG");
  }
  return value;
}

function clonePlacement(placement) {
  return {
    imageId: placement.imageId,
    x: placement.x,
    y: placement.y,
    w: placement.w,
    h: placement.h,
    rotation: placement.rotation,
    border: placement.border,
  };
}

function placementArea(placement) {
  return placement.w * placement.h;
}

function canvasCapacity(canvas) {
  return canvas.width * canvas.height;
}

module.exports = {
  MAX_SIDE,
  MAX_BORDER,
  MAX_COLOR,
  ROTATIONS,
  EngineError,
  createCanvas,
  fitsCanvas,
  createPlacement,
  validateRotation,
  clonePlacement,
  placementArea,
  canvasCapacity,
};
