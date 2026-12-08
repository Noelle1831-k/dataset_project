"use strict";

const MAX_SIDE = 1000;
const MAX_AREA = 1000000;
const STATES = Object.freeze({
  UNTOUCHED: "untouched",
  EDITING: "editing",
  READY: "ready",
});
const REPLACE_MIN_BP = 2500;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createImage(imageId, width, height, bg) {
  if (!Number.isInteger(width) || !Number.isInteger(height)) {
    throw new DomainError("OUT_OF_BOUNDS");
  }
  if (width < 1 || height < 1 || width > MAX_SIDE || height > MAX_SIDE) {
    throw new DomainError("OUT_OF_BOUNDS");
  }
  const area = width * height;
  if (area > MAX_AREA || bg < 0 || bg > 0xffffff) {
    throw new DomainError("OUT_OF_BOUNDS");
  }
  return {
    imageId,
    width,
    height,
    area,
    baseBg: bg,
    bg,
    mask: new Uint8Array(area),
    journal: [],
  };
}

function erasedCount(image) {
  let total = 0;
  for (let index = 0; index < image.mask.length; index += 1) {
    total += image.mask[index];
  }
  return total;
}

function coverageBp(image) {
  return Math.floor((erasedCount(image) * 10000) / image.area);
}

function stateOf(image) {
  const coverage = coverageBp(image);
  if (coverage === 0) {
    return STATES.UNTOUCHED;
  }
  if (coverage === 10000) {
    return STATES.READY;
  }
  return STATES.EDITING;
}

function validRect(image, x, y, w, h) {
  return x >= 0 && y >= 0 && w >= 1 && h >= 1 &&
    x + w <= image.width && y + h <= image.height;
}

module.exports = {
  MAX_SIDE,
  MAX_AREA,
  STATES,
  REPLACE_MIN_BP,
  DomainError,
  createImage,
  erasedCount,
  coverageBp,
  stateOf,
  validRect,
};
