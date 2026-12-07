"use strict";

// Collage entities, symbolic style vocabulary, and frame invariants.
const {
  ProtocolError,
  parseIdentifier,
  parseInteger,
  parsePair,
  requireExact,
} = require("./lexer");

const EFFECTS = ["none", "mono", "warm", "cool", "vignette"];
const MAX_SIDE = 10000;
const MAX_SLOTS = 64;
const MAX_BORDER = 32;

function createTemplateRecord(id, name, canvasW, canvasH, capacity) {
  return {
    id,
    name,
    canvasW,
    canvasH,
    capacity,
    canvasArea() {
      return canvasW * canvasH;
    },
  };
}

function createPhotoRecord(id, templateId, slot, x, y, w, h) {
  return {
    id,
    templateId,
    slot,
    x,
    y,
    w,
    h,
    border: 0,
    effect: "none",
  };
}

function photoArea(photo) {
  return photo.w * photo.h;
}

function cloneTemplate(template) {
  return createTemplateRecord(template.id, template.name, template.canvasW,
    template.canvasH, template.capacity);
}

function clonePhoto(photo) {
  const copy = createPhotoRecord(photo.id, photo.templateId, photo.slot,
    photo.x, photo.y, photo.w, photo.h);
  copy.border = photo.border;
  copy.effect = photo.effect;
  return copy;
}

function checkFrame(x, y, w, h, canvasW, canvasH) {
  if (x < 0 || y < 0 || w < 1 || h < 1) {
    throw new ProtocolError("BAD_ARG");
  }
  if (x + w > canvasW || y + h > canvasH) {
    throw new ProtocolError("BAD_ARG");
  }
}

function createTemplate(fields) {
  requireExact(fields, ["id", "name", "canvas"], ["capacity"]);
  const id = parseIdentifier(fields.id);
  const name = parseIdentifier(fields.name);
  const [canvasW, canvasH] = parsePair(fields.canvas, 1, MAX_SIDE);
  const capacity = parseInteger(fields.capacity === undefined
    ? "4" : fields.capacity, 1, MAX_SLOTS);
  return createTemplateRecord(id, name, canvasW, canvasH, capacity);
}

function buildPhoto(fields, template) {
  requireExact(fields, ["id", "template", "slot", "x", "y", "w", "h"]);
  const id = parseIdentifier(fields.id);
  if (fields.template !== template.id) {
    throw new ProtocolError("BAD_ARG");
  }
  const slot = parseInteger(fields.slot, 1, template.capacity);
  const x = parseInteger(fields.x, 0, MAX_SIDE);
  const y = parseInteger(fields.y, 0, MAX_SIDE);
  const w = parseInteger(fields.w, 1, MAX_SIDE);
  const h = parseInteger(fields.h, 1, MAX_SIDE);
  checkFrame(x, y, w, h, template.canvasW, template.canvasH);
  return createPhotoRecord(id, template.id, slot, x, y, w, h);
}

function applyAdjustment(photo, fields) {
  requireExact(fields, ["id"], ["x", "y", "w", "h"]);
  if (fields.x === undefined && fields.y === undefined &&
      fields.w === undefined && fields.h === undefined) {
    throw new ProtocolError("BAD_ARG");
  }
  const x = parseInteger(fields.x === undefined ? String(photo.x) : fields.x, 0, MAX_SIDE);
  const y = parseInteger(fields.y === undefined ? String(photo.y) : fields.y, 0, MAX_SIDE);
  const w = parseInteger(fields.w === undefined ? String(photo.w) : fields.w, 1, MAX_SIDE);
  const h = parseInteger(fields.h === undefined ? String(photo.h) : fields.h, 1, MAX_SIDE);
  photo.x = x;
  photo.y = y;
  photo.w = w;
  photo.h = h;
  return photo;
}

function applyStyle(photo, fields) {
  requireExact(fields, ["id", "border", "effect"]);
  const border = parseInteger(fields.border, 0, MAX_BORDER);
  const effect = fields.effect.toLowerCase();
  if (!EFFECTS.includes(effect)) {
    throw new ProtocolError("BAD_ARG");
  }
  photo.border = border;
  photo.effect = effect;
  return photo;
}

function frameText(photo) {
  return `${photo.x},${photo.y},${photo.w},${photo.h}`;
}

module.exports = {
  EFFECTS,
  MAX_BORDER,
  MAX_SIDE,
  MAX_SLOTS,
  applyAdjustment,
  applyStyle,
  buildPhoto,
  checkFrame,
  clonePhoto,
  cloneTemplate,
  createTemplate,
  createTemplateRecord,
  frameText,
  photoArea,
};
