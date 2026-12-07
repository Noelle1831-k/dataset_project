"use strict";

const MAX_SHAPES = 512;
const COORD_MAX = 100000;
const SIZE_MAX = 100000;
const GRID_MAX = 4096;
const LAYER_MAX = 9;

const ID_FIELD = 0;
const X_FIELD = 1;
const Y_FIELD = 2;
const W_FIELD = 3;
const H_FIELD = 4;
const L_FIELD = 5;

function newState() {
  return { grid: 0, shapes: [], undo: [] };
}

function makeShape(idValue, x, y, w, h, layer) {
  return [idValue, x, y, w, h, layer];
}

function findIndex(shapes, target) {
  let index = 0;
  while (index < shapes.length) {
    if (shapes[index][ID_FIELD] === target) {
      return index;
    }
    index += 1;
  }
  return -1;
}

function findShape(shapes, target) {
  const index = findIndex(shapes, target);
  if (index < 0) {
    return null;
  }
  return shapes[index];
}

function area(item) {
  return item[W_FIELD] * item[H_FIELD];
}

function layerOf(item) {
  return item[L_FIELD];
}

function capacityLeft(shapes) {
  return MAX_SHAPES - shapes.length;
}

function bboxContains(item, x, y, w, h) {
  if (item[X_FIELD] < x || item[Y_FIELD] < y) {
    return false;
  }
  if (item[X_FIELD] + item[W_FIELD] > x + w) {
    return false;
  }
  if (item[Y_FIELD] + item[H_FIELD] > y + h) {
    return false;
  }
  return true;
}

function boxesOverlap(first, second) {
  const left = Math.max(first[X_FIELD], second[X_FIELD]);
  const right = Math.min(first[X_FIELD] + first[W_FIELD], second[X_FIELD] + second[W_FIELD]);
  if (right - left <= 0) {
    return false;
  }
  const top = Math.max(first[Y_FIELD], second[Y_FIELD]);
  const bottom = Math.min(first[Y_FIELD] + first[H_FIELD], second[Y_FIELD] + second[H_FIELD]);
  if (bottom - top <= 0) {
    return false;
  }
  return true;
}

function sortedIds(shapes) {
  const ids = [];
  for (const item of shapes) {
    ids.push(item[ID_FIELD]);
  }
  ids.sort();
  return ids;
}

module.exports = {
  MAX_SHAPES,
  COORD_MAX,
  SIZE_MAX,
  GRID_MAX,
  LAYER_MAX,
  ID_FIELD,
  X_FIELD,
  Y_FIELD,
  W_FIELD,
  H_FIELD,
  L_FIELD,
  newState,
  makeShape,
  findIndex,
  findShape,
  area,
  layerOf,
  capacityLeft,
  bboxContains,
  boxesOverlap,
  sortedIds,
};
