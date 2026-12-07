"use strict";

const { integerArgs, parseInteger, requireCount, within } = require("./parser");
const { cloneShape, findIndex, getShape, makeShape, removeAt } = require("./store");
const { recordAdd, recordDelete, recordUpdate } = require("./history");
const LIMIT = 1000000;

function validId(shapeId) {
  return shapeId > 0;
}

function validGeometry(x, y, w, h, color, opacity) {
  if (!within(x, -LIMIT, LIMIT) || !within(y, -LIMIT, LIMIT)) {
    return false;
  }
  if (!within(w, 1, LIMIT) || !within(h, 1, LIMIT)) {
    return false;
  }
  if (!within(color, 0, 255) || !within(opacity, 1, 1000)) {
    return false;
  }
  return true;
}

function addShape(state, args) {
  if (!requireCount(args, 8)) {
    return "ERR SYNTAX";
  }
  const values = integerArgs(args);
  if (values === null) {
    return "ERR SYNTAX";
  }
  const [shapeId, layer, x, y, w, h, color, opacity] = values;
  if (!validId(shapeId) || !within(layer, 0, 9)) {
    return "ERR DOMAIN";
  }
  if (!validGeometry(x, y, w, h, color, opacity)) {
    return "ERR DOMAIN";
  }
  if (findIndex(state.shapes, shapeId) >= 0) {
    return "ERR EXISTS";
  }
  recordAdd(state, shapeId);
  state.shapes.push(makeShape(shapeId, layer, x, y, w, h, color, opacity));
  return "OK " + shapeId;
}

function updateShape(state, args) {
  if (!requireCount(args, 7)) {
    return "ERR SYNTAX";
  }
  const values = integerArgs(args);
  if (values === null) {
    return "ERR SYNTAX";
  }
  const [shapeId, x, y, w, h, color, opacity] = values;
  if (!validId(shapeId)) {
    return "ERR DOMAIN";
  }
  if (!validGeometry(x, y, w, h, color, opacity)) {
    return "ERR DOMAIN";
  }
  const shape = getShape(state.shapes, shapeId);
  if (shape === null) {
    return "ERR NOT_FOUND";
  }
  recordUpdate(state, shape);
  shape.x = x;
  shape.y = y;
  shape.w = w;
  shape.h = h;
  shape.color = color;
  shape.opacity = opacity;
  return "OK " + shapeId;
}

function deleteShape(state, args) {
  if (!requireCount(args, 1)) {
    return "ERR SYNTAX";
  }
  let shapeId;
  try {
    shapeId = parseInteger(args[0]);
  } catch (error) {
    return "ERR SYNTAX";
  }
  if (!validId(shapeId)) {
    return "ERR DOMAIN";
  }
  const index = findIndex(state.shapes, shapeId);
  if (index < 0) {
    return "ERR NOT_FOUND";
  }
  const before = cloneShape(state.shapes[index]);
  recordDelete(state, index, before);
  removeAt(state.shapes, index);
  return "OK " + shapeId;
}

module.exports = { addShape, updateShape, deleteShape };
