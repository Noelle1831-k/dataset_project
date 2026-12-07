"use strict";

function makeShape(shapeId, layer, x, y, w, h, color, opacity) {
  return {
    id: shapeId,
    layer: layer,
    x: x,
    y: y,
    w: w,
    h: h,
    color: color,
    opacity: opacity,
  };
}

function cloneShape(shape) {
  return Object.assign({}, shape);
}

function shapeArea(shape) {
  return shape.w * shape.h;
}

function findIndex(shapes, shapeId) {
  for (let index = 0; index < shapes.length; index += 1) {
    if (shapes[index].id === shapeId) {
      return index;
    }
  }
  return -1;
}

function getShape(shapes, shapeId) {
  const index = findIndex(shapes, shapeId);
  return index < 0 ? null : shapes[index];
}

function insertAt(shapes, index, shape) {
  shapes.splice(index, 0, shape);
}

function removeAt(shapes, index) {
  return shapes.splice(index, 1)[0];
}

function initState() {
  return { shapes: [], history: [] };
}

module.exports = {
  makeShape, cloneShape, shapeArea, findIndex, getShape,
  insertAt, removeAt, initState,
};
