"use strict";

const { LexError, decodeEnum, decodeId, decodeNote } = require("./lexer");

const KINDS = Object.freeze(["rect", "ellipse", "text", "icon", "image"]);
const STYLES = Object.freeze(["solid", "outline", "dashed"]);
const LABELS = Object.freeze(["flow", "ref", "group"]);
const CANVAS_W = 1000;
const CANVAS_H = 1000;
const MIN_SCALE_BP = 100;
const MAX_SCALE_BP = 40000;

function clamp(value, lo, hi) {
  if (value < lo) {
    return lo;
  }
  if (value > hi) {
    return hi;
  }
  return value;
}

function fitsCanvas(x, y, w, h) {
  if (x < 0 || y < 0 || w < 1 || h < 1) {
    return false;
  }
  if (x > CANVAS_W || y > CANVAS_H || w > CANVAS_W || h > CANVAS_H) {
    return false;
  }
  return x + w <= CANVAS_W && y + h <= CANVAS_H;
}

function buildElement(eid, kind, x, y, w, h, style, note) {
  decodeId(eid);
  decodeEnum(kind, KINDS);
  decodeEnum(style, STYLES);
  if (!fitsCanvas(x, y, w, h)) {
    throw new LexError("BAD_ARG");
  }
  if (note) {
    decodeNote(note);
  }
  return { eid, kind, x, y, w, h, style, note };
}

function cloneElement(element) {
  return {
    eid: element.eid,
    kind: element.kind,
    x: element.x,
    y: element.y,
    w: element.w,
    h: element.h,
    style: element.style,
    note: element.note,
  };
}

function applyMove(element, dx, dy) {
  element.x = clamp(element.x + dx, 0, CANVAS_W - element.w);
  element.y = clamp(element.y + dy, 0, CANVAS_H - element.h);
  return element;
}

function applyScale(element, scaleBp) {
  if (scaleBp < MIN_SCALE_BP || scaleBp > MAX_SCALE_BP) {
    throw new LexError("BAD_ARG");
  }
  const nextW = Math.floor((element.w * scaleBp) / 10000);
  const nextH = Math.floor((element.h * scaleBp) / 10000);
  element.w = clamp(nextW, 1, CANVAS_W - element.x);
  element.h = clamp(nextH, 1, CANVAS_H - element.y);
  return element;
}

function elementFields(element) {
  return `id=${element.eid} kind=${element.kind} x=${element.x} y=${element.y} ` +
    `w=${element.w} h=${element.h} style=${element.style}`;
}

module.exports = {
  KINDS,
  STYLES,
  LABELS,
  CANVAS_W,
  CANVAS_H,
  MIN_SCALE_BP,
  MAX_SCALE_BP,
  clamp,
  fitsCanvas,
  buildElement,
  cloneElement,
  applyMove,
  applyScale,
  elementFields,
};
