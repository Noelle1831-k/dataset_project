"use strict";
const KINDS = ["rect", "ellipse", "path"];
const UPDATE_FIELDS = ["w", "h", "fill"];
const MAX_DIMENSION = 4096;
const MAX_FILL = 10000;
const MAX_ID = 1000000000;

function areaOf(shape) {
  return shape.width * shape.height;
}

function cloneShape(shape) {
  return { id: shape.id, kind: shape.kind, width: shape.width,
    height: shape.height, fill: shape.fill };
}

function validateId(value) {
  return Number.isSafeInteger(value) && value >= 1 && value <= MAX_ID;
}

function validateKind(kind) {
  return KINDS.includes(kind);
}

function validateField(field) {
  return UPDATE_FIELDS.includes(field);
}

function validateValue(field, value) {
  if (!Number.isSafeInteger(value)) return false;
  if (field === "w" || field === "h") {
    return value >= 1 && value <= MAX_DIMENSION;
  }
  return value >= 0 && value <= MAX_FILL;
}

function buildShape(id, kind, width, height, fill) {
  if (!validateId(id) || !validateKind(kind)) return null;
  if (!validateValue("w", width) || !validateValue("h", height)) return null;
  if (!validateValue("fill", fill)) return null;
  return { id, kind, width, height, fill };
}

function shapeLine(shape) {
  return "SHAPE id=" + shape.id + " kind=" + shape.kind + " w=" + shape.width +
    " h=" + shape.height + " fill=" + shape.fill + " area=" + areaOf(shape);
}

module.exports = { KINDS, MAX_DIMENSION, MAX_FILL, areaOf, buildShape,
  cloneShape, shapeLine, validateField, validateId, validateKind,
  validateValue };
