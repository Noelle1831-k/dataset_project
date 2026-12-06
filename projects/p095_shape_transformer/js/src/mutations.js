"use strict";

const parser = require("./parser");
const history = require("./history");
const store = require("./store");

function fail(code) {
  console.log("ERR " + code);
  return false;
}

function insideCanvas(state, shape) {
  if (shape.x < 0 || shape.y < 0) {
    return false;
  }
  if (shape.x + shape.w > state.cw || shape.y + shape.h > state.ch) {
    return false;
  }
  return true;
}

function cmdCanvas(state, toks) {
  if (toks.length !== 3) {
    return fail("SYNTAX");
  }
  const width = parser.parseInteger(toks[1]);
  const height = parser.parseInteger(toks[2]);
  if (!parser.inRange(width, 1, 100000) || !parser.inRange(height, 1, 100000)) {
    return fail("ARG");
  }
  state.cw = width;
  state.ch = height;
  state.shapes = [];
  state.history = [];
  console.log("OK CANVAS " + width + " " + height);
  return true;
}

function cmdDef(state, toks) {
  if (toks.length !== 7) {
    return fail("SYNTAX");
  }
  const shapeId = toks[1];
  const kind = toks[2];
  if (!parser.validId(shapeId) || !parser.validKind(kind)) {
    return fail("ARG");
  }
  const x = parser.parseInteger(toks[3]);
  const y = parser.parseInteger(toks[4]);
  const w = parser.parseInteger(toks[5]);
  const h = parser.parseInteger(toks[6]);
  if (!parser.inRange(x, 0, 100000) || !parser.inRange(y, 0, 100000)) {
    return fail("ARG");
  }
  if (!parser.inRange(w, 1, 100000) || !parser.inRange(h, 1, 100000)) {
    return fail("ARG");
  }
  if (store.findIndex(state, shapeId) >= 0) {
    return fail("DUP");
  }
  const candidate = {
    id: shapeId,
    kind,
    x,
    y,
    w,
    h,
    rot: 0,
    skew: 0,
    area: 0,
  };
  if (!insideCanvas(state, candidate)) {
    return fail("BOUNDS");
  }
  store.refreshArea(candidate);
  if (!store.addShape(state, candidate)) {
    return fail("FULL");
  }
  history.record(state, "DEF", candidate);
  console.log("OK DEF " + shapeId);
  return true;
}

function cmdApply(state, toks) {
  if (toks.length < 4) {
    return fail("SYNTAX");
  }
  const shapeId = toks[1];
  const op = toks[2];
  if (!parser.validId(shapeId) || !parser.validOp(op)) {
    return fail("ARG");
  }
  const expected = op === "MOVE" ? 5 : 4;
  if (toks.length !== expected) {
    return fail("SYNTAX");
  }
  const index = store.findIndex(state, shapeId);
  if (index < 0) {
    return fail("NOENT");
  }
  const old = store.copyShape(state.shapes[index]);
  const candidate = store.copyShape(old);
  if (op === "MOVE") {
    const dx = parser.parseInteger(toks[3]);
    const dy = parser.parseInteger(toks[4]);
    if (!parser.inRange(dx, -100000, 100000) || !parser.inRange(dy, -100000, 100000)) {
      return fail("ARG");
    }
    candidate.x = old.x + dx;
    candidate.y = old.y + dy;
  } else if (op === "SCALE") {
    const pct = parser.parseInteger(toks[3]);
    if (!parser.inRange(pct, 1, 400)) {
      return fail("ARG");
    }
    candidate.w = Math.max(1, Math.floor((old.w * pct) / 100));
    candidate.h = Math.max(1, Math.floor((old.h * pct) / 100));
  } else if (op === "ROTATE") {
    const deg = parser.parseInteger(toks[3]);
    if (deg !== 0 && deg !== 90 && deg !== 180 && deg !== 270) {
      return fail("ARG");
    }
    if (deg === 90 || deg === 270) {
      candidate.w = old.h;
      candidate.h = old.w;
    }
    candidate.rot = (old.rot + deg) % 360;
  } else {
    const delta = parser.parseInteger(toks[3]);
    if (!parser.inRange(delta, -50, 50)) {
      return fail("ARG");
    }
    const newSkew = old.skew + delta;
    if (newSkew < -100 || newSkew > 100) {
      return fail("ARG");
    }
    candidate.skew = newSkew;
    candidate.w = old.w + Math.floor((Math.abs(delta) * old.h) / 100);
  }
  if (!insideCanvas(state, candidate)) {
    return fail("BOUNDS");
  }
  store.refreshArea(candidate);
  history.record(state, "APPLY", old);
  state.shapes[index] = candidate;
  console.log("OK APPLY " + shapeId + " " + op);
  return true;
}

function cmdDelete(state, toks) {
  if (toks.length !== 2) {
    return fail("SYNTAX");
  }
  const shapeId = toks[1];
  if (!parser.validId(shapeId)) {
    return fail("ARG");
  }
  const index = store.findIndex(state, shapeId);
  if (index < 0) {
    return fail("NOENT");
  }
  const old = store.removeAt(state, index);
  history.record(state, "DELETE", old);
  console.log("OK DELETE " + shapeId);
  return true;
}

module.exports = { cmdCanvas, cmdDef, cmdApply, cmdDelete };
