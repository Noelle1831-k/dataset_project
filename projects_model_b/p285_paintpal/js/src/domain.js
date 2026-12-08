"use strict";

// PaintPal constants, entity construction, and integer policy boundaries.

const BRUSHES = ["AIRBRUSH", "CHALK", "INK", "MARKER", "PENCIL"];
const BLENDS = ["MULTIPLY", "NORMAL", "OVERLAY", "SCREEN"];
const SORTS = ["id_asc", "opacity_desc", "recent", "size_asc"];
const LOW_OPACITY = 2500;
const HIGH_OPACITY = 7500;
const OVERSIZE_LIMIT = 256;
const MAX_SIZE = 512;
const MAX_OPACITY = 10000;

function validIdentifier(text) {
  if (!text || text.length > 16) {
    return false;
  }
  return [...text].every((ch) => {
    const code = ch.charCodeAt(0);
    return (code >= 48 && code <= 57)
      || (code >= 65 && code <= 90)
      || (code >= 97 && code <= 122)
      || ch === "_" || ch === "-";
  });
}

function buildStroke(ident, brush, size, opacity, blend, sequence) {
  if (!validIdentifier(ident)) {
    return { stroke: null, error: "ERR BAD_VALUE" };
  }
  if (!BRUSHES.includes(brush) || !BLENDS.includes(blend)) {
    return { stroke: null, error: "ERR BAD_VALUE" };
  }
  if (size < 1 || size > MAX_SIZE || opacity < 0 || opacity > MAX_OPACITY) {
    return { stroke: null, error: "ERR BAD_VALUE" };
  }
  return {
    stroke: { ident, brush, size, opacity, blend, sequence },
    error: null,
  };
}

function cloneStroke(stroke, sequence = null) {
  if (stroke === null || stroke === undefined) {
    return null;
  }
  return {
    ident: stroke.ident,
    brush: stroke.brush,
    size: stroke.size,
    opacity: stroke.opacity,
    blend: stroke.blend,
    sequence: sequence === null ? stroke.sequence : sequence,
  };
}

function isLow(opacity) {
  return opacity < LOW_OPACITY;
}

function isHigh(opacity) {
  return opacity >= HIGH_OPACITY;
}

function isOversize(size) {
  return size > OVERSIZE_LIMIT;
}

function blendChoices() {
  return BLENDS.slice();
}

module.exports = {
  BRUSHES,
  BLENDS,
  SORTS,
  LOW_OPACITY,
  HIGH_OPACITY,
  OVERSIZE_LIMIT,
  MAX_SIZE,
  MAX_OPACITY,
  validIdentifier,
  buildStroke,
  cloneStroke,
  isLow,
  isHigh,
  isOversize,
  blendChoices,
};
