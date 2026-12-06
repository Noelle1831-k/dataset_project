"use strict";

const MAX_SHAPES = 1000;
const MAX_HISTORY = 2000;
const KINDS = ["rect", "circle", "tri"];

function newState(width, height) {
  return { cw: width, ch: height, shapes: [], history: [] };
}

function copyShape(shape) {
  return {
    id: shape.id,
    kind: shape.kind,
    x: shape.x,
    y: shape.y,
    w: shape.w,
    h: shape.h,
    rot: shape.rot,
    skew: shape.skew,
    area: shape.area,
  };
}

function findIndex(state, shapeId) {
  for (let i = 0; i < state.shapes.length; i += 1) {
    if (state.shapes[i].id === shapeId) {
      return i;
    }
  }
  return -1;
}

function shapeArea(shape) {
  const base = shape.w * shape.h;
  if (shape.kind === "rect") {
    return base;
  }
  if (shape.kind === "tri") {
    return Math.floor((base + 1) / 2);
  }
  return Math.floor((3 * base) / 4);
}

function refreshArea(shape) {
  shape.area = shapeArea(shape);
  return shape.area;
}

function addShape(state, shape) {
  if (state.shapes.length >= MAX_SHAPES) {
    return false;
  }
  refreshArea(shape);
  state.shapes.push(shape);
  return true;
}

function removeAt(state, index) {
  if (index < 0 || index >= state.shapes.length) {
    return null;
  }
  return state.shapes.splice(index, 1)[0];
}

function countKind(state, kind) {
  let total = 0;
  const shapes = state.shapes;
  for (let i = 0; i < shapes.length; i += 1) {
    if (shapes[i].kind === kind) {
      total += 1;
    }
  }
  return total;
}

function kindIndex(kind) {
  for (let i = 0; i < KINDS.length; i += 1) {
    if (KINDS[i] === kind) {
      return i;
    }
  }
  return -1;
}

module.exports = {
  MAX_SHAPES,
  MAX_HISTORY,
  KINDS,
  newState,
  copyShape,
  findIndex,
  shapeArea,
  refreshArea,
  addShape,
  removeAt,
  countKind,
  kindIndex,
};
