"use strict";

const { LexError, checkKeys, parseId, parseInteger, parseKind } = require("./lexer");

const CANVAS_W = 1000;
const CANVAS_H = 1000;
const KINDS = ["box", "text", "image"];
const MAX_LAYER = 99;

function checkedInt(fields, key, low, high) {
  const number = parseInteger(fields[key], key);
  if (number < low || number > high) throw new LexError("ARG");
  return number;
}

function createElement(fields) {
  checkKeys(fields, ["id", "kind", "x", "y", "w", "h", "layer"]);
  return {
    eid: parseId(fields.id),
    kind: parseKind(fields.kind),
    x: checkedInt(fields, "x", 0, 9999),
    y: checkedInt(fields, "y", 0, 9999),
    w: checkedInt(fields, "w", 1, 9999),
    h: checkedInt(fields, "h", 1, 9999),
    layer: checkedInt(fields, "layer", 0, MAX_LAYER),
  };
}

function applyUpdate(element, fields) {
  checkKeys(fields, [], ["kind", "x", "y", "w", "h", "layer"]);
  if (Object.keys(fields).length === 0) throw new LexError("ARG");
  const next = { ...element };
  if (Object.hasOwn(fields, "kind")) next.kind = parseKind(fields.kind);
  if (Object.hasOwn(fields, "x")) next.x = checkedInt(fields, "x", 0, 9999);
  if (Object.hasOwn(fields, "y")) next.y = checkedInt(fields, "y", 0, 9999);
  if (Object.hasOwn(fields, "w")) next.w = checkedInt(fields, "w", 1, 9999);
  if (Object.hasOwn(fields, "h")) next.h = checkedInt(fields, "h", 1, 9999);
  if (Object.hasOwn(fields, "layer")) next.layer = checkedInt(fields, "layer", 0, MAX_LAYER);
  return next;
}

function area(element) {
  return element.w * element.h;
}

function right(element) {
  return element.x + element.w;
}

function bottom(element) {
  return element.y + element.h;
}

function renderRow(element) {
  return `ROW id=${element.eid} kind=${element.kind} x=${element.x} y=${element.y} ` +
    `w=${element.w} h=${element.h} layer=${element.layer} area=${area(element)}`;
}

function overlapArea(left, rightItem) {
  const width = Math.min(right(left), right(rightItem)) - Math.max(left.x, rightItem.x);
  const height = Math.min(bottom(left), bottom(rightItem)) - Math.max(left.y, rightItem.y);
  return width <= 0 || height <= 0 ? 0 : width * height;
}

module.exports = {
  CANVAS_W, CANVAS_H, KINDS, MAX_LAYER, createElement, applyUpdate,
  area, right, bottom, renderRow, overlapArea,
};
