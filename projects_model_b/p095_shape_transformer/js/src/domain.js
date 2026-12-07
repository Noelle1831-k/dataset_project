"use strict";

const { parseInteger } = require("./lexer");

const RECT = "rect";
const CIRCLE = "circle";
const POLYGON = "polygon";
const TYPES = [RECT, CIRCLE, POLYGON];
const TINY_LIMIT = 100;
const LARGE_LIMIT = 2000000;

function cloneShape(shape) {
  return Object.assign({}, shape);
}

function nominalArea(shape) {
  if (shape.kind === RECT) {
    return shape.w * shape.h;
  }
  if (shape.kind === CIRCLE) {
    return Math.floor((314 * shape.r * shape.r) / 100);
  }
  return Math.floor((shape.w * shape.h * shape.sides) / 4);
}

function shapeArea(shape) {
  let numerator = nominalArea(shape) * shape.scale;
  numerator *= 100 + Math.abs(shape.skew);
  numerator *= 100 - shape.distort;
  return Math.floor(numerator / 1000000);
}

function shapeStatus(shape) {
  const value = shapeArea(shape);
  if (value < TINY_LIMIT) {
    return "tiny";
  }
  if (value > LARGE_LIMIT) {
    return "large";
  }
  return "normal";
}

function validIdent(value) {
  return typeof value === "string" && /^[A-Za-z0-9_]{1,16}$/.test(value);
}

function buildShape(args) {
  if (!Object.prototype.hasOwnProperty.call(args, "id") ||
      !Object.prototype.hasOwnProperty.call(args, "type")) {
    return { shape: null, error: "ARG" };
  }
  const ident = args.id;
  const kind = args.type;
  if (!validIdent(ident)) {
    return { shape: null, error: "ARG" };
  }
  if (!TYPES.includes(kind)) {
    return { shape: null, error: "TYPE" };
  }
  const allowed = new Set(["id", "type", "x", "y"]);
  if (kind === CIRCLE) {
    allowed.add("r");
  } else {
    allowed.add("w");
    allowed.add("h");
    if (kind === POLYGON) {
      allowed.add("sides");
    }
  }
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) {
      return { shape: null, error: "ARG" };
    }
  }
  const x = parseInteger(args.x === undefined ? "0" : args.x, -10000, 10000);
  const y = parseInteger(args.y === undefined ? "0" : args.y, -10000, 10000);
  if (x === null || y === null) {
    return { shape: null, error: "ARG" };
  }
  if (kind === CIRCLE) {
    const r = parseInteger(args.r, 1, 10000);
    if (r === null) {
      return { shape: null, error: "ARG" };
    }
    return { shape: { ident, kind, x, y, w: 0, h: 0, r, sides: 0,
      scale: 100, rot: 0, skew: 0, distort: 0, transforms: 0 }, error: null };
  }
  const w = parseInteger(args.w, 1, 10000);
  const h = parseInteger(args.h, 1, 10000);
  if (w === null || h === null) {
    return { shape: null, error: "ARG" };
  }
  const sides = kind === RECT
    ? 4 : parseInteger(args.sides === undefined ? "5" : args.sides, 3, 12);
  if (sides === null) {
    return { shape: null, error: "ARG" };
  }
  return { shape: { ident, kind, x, y, w, h, r: 0, sides, scale: 100,
    rot: 0, skew: 0, distort: 0, transforms: 0 }, error: null };
}

module.exports = {
  RECT, CIRCLE, POLYGON, TYPES, TINY_LIMIT, LARGE_LIMIT,
  cloneShape, nominalArea, shapeArea, shapeStatus, validIdent, buildShape,
};
