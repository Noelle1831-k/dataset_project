"use strict";
// Domain entities, bounds, filter constants, and rolling checksum semantics.
const HASH_MOD = 1000000007;
const MAX_DIM = 4096;
const MAX_TEXT = 200;
const MAX_SHAPES = 100;
const FILTER_CODES = Object.freeze({
  NONE: 0,
  GRAY: 1,
  SEPIA: 2,
  BLUR: 3,
  SHARPEN: 4
});
const SHAPE_FACTORS = Object.freeze({ RECT: 1, CIRCLE: 1, TRIANGLE: 1, LINE: 1 });
const EDIT_CODES = Object.freeze({
  CROP: 1, RESIZE: 2, ROTATE: 3, BRIGHT: 4,
  CONTRAST: 5, FILTER: 6, TEXT: 7, SHAPE: 8
});

function inRange(value, low, high) {
  return value !== null && low <= value && value <= high;
}

function validFilter(name) {
  return Object.prototype.hasOwnProperty.call(FILTER_CODES, name);
}

function validShape(kind) {
  return Object.prototype.hasOwnProperty.call(SHAPE_FACTORS, kind);
}

function checksumSeed(width, height, background) {
  return (width * 100003 + height * 100019 + background * 1009 + 17) % HASH_MOD;
}

function newImage(id, width, height, background) {
  return {
    id, width, height, bg: background,
    bright: 0, contrast: 0, rotation: 0, filterName: "NONE",
    texts: 0, textlen: 0, shapes: 0, area: 0, revision: 0,
    checksum: checksumSeed(width, height, background), active: true
  };
}

function cloneImage(image) {
  return {
    id: image.id, width: image.width, height: image.height, bg: image.bg,
    bright: image.bright, contrast: image.contrast,
    rotation: image.rotation, filterName: image.filterName,
    texts: image.texts, textlen: image.textlen, shapes: image.shapes,
    area: image.area, revision: image.revision,
    checksum: image.checksum, active: image.active
  };
}

function ink(image) {
  return image.textlen * 10 + image.area;
}

function stamp(image, operation, first = 0, second = 0) {
  image.revision += 1;
  let mixed = image.checksum * 131 + EDIT_CODES[operation] * 1009;
  mixed += Math.abs(first) * 17 + Math.abs(second) * 13 + image.revision * 37;
  image.checksum = mixed % HASH_MOD;
}

function stateName(image) {
  return image.active ? "active" : "removed";
}

module.exports = {
  HASH_MOD, MAX_DIM, MAX_TEXT, MAX_SHAPES, FILTER_CODES, SHAPE_FACTORS,
  EDIT_CODES, inRange, validFilter, validShape, checksumSeed, newImage,
  cloneImage, ink, stamp, stateName
};
