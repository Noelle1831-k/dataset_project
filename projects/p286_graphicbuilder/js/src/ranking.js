"use strict";

const { parseInteger, requireCount } = require("./parser");
const { shapeArea } = require("./store");

function rankedShapes(shapes, count) {
  const ordered = shapes.slice().sort((left, right) => {
    const byArea = shapeArea(right) - shapeArea(left);
    if (byArea !== 0) {
      return byArea;
    }
    return left.id - right.id;
  });
  return ordered.slice(0, count);
}

function topCommand(state, args) {
  if (!requireCount(args, 1)) {
    return ["ERR SYNTAX"];
  }
  let requested;
  try {
    requested = parseInteger(args[0]);
  } catch (error) {
    return ["ERR SYNTAX"];
  }
  if (requested < 0) {
    return ["ERR DOMAIN"];
  }
  const selected = rankedShapes(state.shapes, requested);
  const lines = ["COUNT " + selected.length];
  let position = 0;
  for (const shape of selected) {
    position += 1;
    lines.push("RANK " + position + " " + shape.id + " " + shapeArea(shape));
  }
  return lines;
}

module.exports = { rankedShapes, topCommand };
