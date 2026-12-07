"use strict";

const parser = require("./parser");
const store = require("./store");

const NEIGHBORS = [[1, 0], [-1, 0], [0, 1], [0, -1]];

function opInit(engine, args) {
  const width = args[0];
  const height = args[1];
  if (!parser.capacityOk(width, height)) {
    return [false, "ERR RANGE"];
  }
  engine.canvas = store.makeCanvas(width, height, 1);
  return [true, "OK INIT " + store.dimsText(engine.canvas)];
}

function opSet(engine, args) {
  const canvas = engine.canvas;
  if (canvas === null) {
    return [false, "ERR NO_CANVAS"];
  }
  const x = args[0];
  const y = args[1];
  const value = args[2];
  if (!parser.inRange(value, 0, 1)) {
    return [false, "ERR RANGE"];
  }
  if (!canvas.inside(x, y)) {
    return [false, "ERR RANGE"];
  }
  canvas.put(x, y, value);
  return [true, "OK SET"];
}

function opRect(engine, args) {
  const canvas = engine.canvas;
  if (canvas === null) {
    return [false, "ERR NO_CANVAS"];
  }
  const x1 = args[0];
  const y1 = args[1];
  const x2 = args[2];
  const y2 = args[3];
  const value = args[4];
  if (!parser.inRange(value, 0, 1)) {
    return [false, "ERR RANGE"];
  }
  if (x1 > x2 || y1 > y2) {
    return [false, "ERR RANGE"];
  }
  if (!canvas.inside(x1, y1) || !canvas.inside(x2, y2)) {
    return [false, "ERR RANGE"];
  }
  let changed = 0;
  for (let y = y1; y <= y2; y += 1) {
    for (let x = x1; x <= x2; x += 1) {
      if (canvas.get(x, y) === value) {
        continue;
      }
      canvas.put(x, y, value);
      changed += 1;
    }
  }
  return [true, "OK RECT " + String(changed)];
}

function opFlood(engine, args) {
  const canvas = engine.canvas;
  if (canvas === null) {
    return [false, "ERR NO_CANVAS"];
  }
  const x = args[0];
  const y = args[1];
  const value = args[2];
  if (!parser.inRange(value, 0, 1)) {
    return [false, "ERR RANGE"];
  }
  if (!canvas.inside(x, y)) {
    return [false, "ERR RANGE"];
  }
  const target = canvas.get(x, y);
  if (target === value) {
    return [true, "OK FLOOD 0"];
  }
  const stack = [[x, y]];
  canvas.put(x, y, value);
  let changed = 1;
  while (stack.length > 0) {
    const cell = stack.pop();
    const cx = cell[0];
    const cy = cell[1];
    for (const dir of NEIGHBORS) {
      const nx = cx + dir[0];
      const ny = cy + dir[1];
      if (!canvas.inside(nx, ny)) {
        continue;
      }
      if (canvas.get(nx, ny) !== target) {
        continue;
      }
      canvas.put(nx, ny, value);
      changed += 1;
      stack.push([nx, ny]);
    }
  }
  return [true, "OK FLOOD " + String(changed)];
}

function opCrop(engine, args) {
  const canvas = engine.canvas;
  if (canvas === null) {
    return [false, "ERR NO_CANVAS"];
  }
  const x1 = args[0];
  const y1 = args[1];
  const x2 = args[2];
  const y2 = args[3];
  if (x1 > x2 || y1 > y2) {
    return [false, "ERR RANGE"];
  }
  if (!canvas.inside(x1, y1) || !canvas.inside(x2, y2)) {
    return [false, "ERR RANGE"];
  }
  const width = x2 - x1 + 1;
  const height = y2 - y1 + 1;
  const cropped = new store.Canvas(width, height, 0);
  for (let y = 0; y < height; y += 1) {
    for (let x = 0; x < width; x += 1) {
      cropped.put(x, y, canvas.get(x1 + x, y1 + y));
    }
  }
  engine.canvas = cropped;
  return [true, "OK CROP " + store.dimsText(cropped)];
}

module.exports = { opInit, opSet, opRect, opFlood, opCrop };
