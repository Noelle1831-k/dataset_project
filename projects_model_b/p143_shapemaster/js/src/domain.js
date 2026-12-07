"use strict";
// Immutable-at-the-API shape values and integer-grid area estimates.
const { LexError, ensureKeys, readEnum, readId, readInt } = require("./lexer");

const KINDS = Object.freeze(["RECT", "CIRCLE", "TRI", "POLY"]);
const TINTS = Object.freeze(["RED", "BLUE", "GREEN", "GOLD", "GRAY"]);
const DEFINE_KEYS = ["id", "kind", "x", "y", "w", "h", "layer", "tint"];
const UPDATE_KEYS = ["id", "kind", "x", "y", "w", "h", "layer", "tint"];
const X_LIMIT = 10000;
const SIZE_LIMIT = 10000;

function createShape(ident, kind, x, y, w, h, layer, tint) {
  return {
    id: ident,
    kind,
    x,
    y,
    w,
    h,
    layer,
    tint,
    area() {
      const cell = this.w * this.h;
      if (this.kind === "TRI") return Math.floor(cell / 2);
      if (this.kind === "CIRCLE") return Math.floor((3 * cell) / 4);
      if (this.kind === "POLY") return Math.floor((4 * cell) / 5);
      return cell;
    },
    clone() {
      return createShape(this.id, this.kind, this.x, this.y, this.w, this.h, this.layer, this.tint);
    },
  };
}

function ensureGeometry(kind, x, y, w, h, layer) {
  if (!KINDS.includes(kind)) throw new LexError("BAD_ARG");
  if (x < -X_LIMIT || x > X_LIMIT || y < -X_LIMIT || y > X_LIMIT) throw new LexError("RANGE");
  if (w < 1 || w > SIZE_LIMIT || h < 1 || h > SIZE_LIMIT) throw new LexError("RANGE");
  if (layer < 0 || layer > 9) throw new LexError("RANGE");
}

function buildShape(pairs) {
  ensureKeys(pairs, DEFINE_KEYS);
  const ident = readId(pairs);
  const kind = readEnum(pairs, "kind", KINDS, { required: true });
  const x = readInt(pairs, "x", { defaultValue: 0, low: -X_LIMIT, high: X_LIMIT });
  const y = readInt(pairs, "y", { defaultValue: 0, low: -X_LIMIT, high: X_LIMIT });
  const w = readInt(pairs, "w", { required: true, low: 1, high: SIZE_LIMIT });
  const h = readInt(pairs, "h", { required: true, low: 1, high: SIZE_LIMIT });
  const layer = readInt(pairs, "layer", { defaultValue: 0, low: 0, high: 9 });
  const tint = readEnum(pairs, "tint", TINTS, { defaultValue: "GRAY" });
  ensureGeometry(kind, x, y, w, h, layer);
  return createShape(ident, kind, x, y, w, h, layer, tint);
}

function mergeShape(shape, pairs) {
  ensureKeys(pairs, UPDATE_KEYS);
  if (Object.keys(pairs).length === 0) throw new LexError("BAD_ARG");
  const ident = readId(pairs);
  if (ident !== shape.id) throw new LexError("BAD_ARG");
  const kind = readEnum(pairs, "kind", KINDS, { defaultValue: shape.kind });
  const x = readInt(pairs, "x", { defaultValue: shape.x, low: -X_LIMIT, high: X_LIMIT });
  const y = readInt(pairs, "y", { defaultValue: shape.y, low: -X_LIMIT, high: X_LIMIT });
  const w = readInt(pairs, "w", { defaultValue: shape.w, low: 1, high: SIZE_LIMIT });
  const h = readInt(pairs, "h", { defaultValue: shape.h, low: 1, high: SIZE_LIMIT });
  const layer = readInt(pairs, "layer", { defaultValue: shape.layer, low: 0, high: 9 });
  const tint = readEnum(pairs, "tint", TINTS, { defaultValue: shape.tint });
  ensureGeometry(kind, x, y, w, h, layer);
  return createShape(shape.id, kind, x, y, w, h, layer, tint);
}

module.exports = { KINDS, TINTS, buildShape, mergeShape };
