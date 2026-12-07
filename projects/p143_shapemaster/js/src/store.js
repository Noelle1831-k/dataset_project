"use strict";

function shapeArea(shape) {
  const w = shape.w;
  const h = shape.h;
  if (shape.type === "rect") {
    return w * h;
  }
  if (shape.type === "tri") {
    return Math.floor((w * h) / 2);
  }
  if (shape.type === "poly") {
    return Math.floor((w * h * 3) / 4);
  }
  const radius = Math.floor((w + 1) / 2);
  return 3 * radius * radius;
}

function newShape(sid, kind, x, y, w, h, color, seq) {
  return {
    id: sid,
    type: kind,
    x: x,
    y: y,
    w: w,
    h: h,
    color: color,
    group: 0,
    seq: seq,
    area: 0,
  };
}

function initState() {
  return { shapes: new Map(), sequence: 0, history: [] };
}

function addShape(state, shape) {
  state.shapes.set(shape.id, shape);
  state.sequence += 1;
  if (state.sequence <= 0) {
    state.sequence = 1;
  }
  return true;
}

function findShape(state, sid) {
  const hit = state.shapes.get(sid);
  return hit === undefined ? null : hit;
}

function allShapes(state) {
  const items = Array.from(state.shapes.values());
  items.sort((a, b) => {
    if (a.seq !== b.seq) {
      return a.seq - b.seq;
    }
    return a.id - b.id;
  });
  return items;
}

function snapshot(state) {
  const frame = new Map();
  for (const [sid, shape] of state.shapes) {
    frame.set(sid, Object.assign({}, shape));
  }
  return frame;
}

function restore(state, frame) {
  state.shapes = new Map();
  for (const [sid, shape] of frame) {
    state.shapes.set(sid, Object.assign({}, shape));
  }
  return state.shapes.size;
}

module.exports = {
  shapeArea,
  newShape,
  initState,
  addShape,
  findShape,
  allShapes,
  snapshot,
  restore,
};
