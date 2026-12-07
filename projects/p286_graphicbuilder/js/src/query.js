"use strict";

const { parseInteger, requireCount, within } = require("./parser");
const { shapeArea } = require("./store");

function collectLayer(shapes, layer) {
  const selected = [];
  for (const shape of shapes) {
    if (layer === -1 || shape.layer === layer) {
      selected.push(shape);
    }
  }
  selected.sort((left, right) => left.id - right.id);
  return selected;
}

function formatShape(shape) {
  return "SHAPE " + shape.id + " " + shape.layer + " " + shape.x + " " +
    shape.y + " " + shape.w + " " + shape.h + " " + shape.color + " " +
    shape.opacity + " " + shapeArea(shape);
}

function listCommand(state, args) {
  if (!requireCount(args, 1)) {
    return ["ERR SYNTAX"];
  }
  let layer;
  try {
    layer = parseInteger(args[0]);
  } catch (error) {
    return ["ERR SYNTAX"];
  }
  if (layer !== -1 && !within(layer, 0, 9)) {
    return ["ERR DOMAIN"];
  }
  const selected = collectLayer(state.shapes, layer);
  const lines = ["COUNT " + selected.length];
  for (const shape of selected) {
    lines.push(formatShape(shape));
  }
  return lines;
}

module.exports = { collectLayer, formatShape, listCommand };
