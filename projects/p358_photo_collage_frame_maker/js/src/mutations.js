"use strict";

const parser = require("./parser");
const store = require("./store");

function ok() {
  return "OK";
}

function fail(code) {
  return "ERR " + code;
}

function fits(state, x, y, w, h) {
  if (x < 0 || y < 0) {
    return false;
  }
  if (w < 1 || h < 1) {
    return false;
  }
  if (x + w > state.canvasW) {
    return false;
  }
  if (y + h > state.canvasH) {
    return false;
  }
  return true;
}

function cmdCanvas(state, hist, args) {
  const vals = parser.intArgs(args, 2);
  if (vals === null) {
    return fail("E_ARGS");
  }
  const w = vals[0];
  const h = vals[1];
  if (w < 1 || w > 4096 || h < 1 || h > 4096) {
    return fail("E_RANGE");
  }
  hist.push(state);
  state.canvasW = w;
  state.canvasH = h;
  state.places = new Map();
  return ok();
}

function cmdImage(state, hist, args) {
  const vals = parser.intArgs(args, 3);
  if (vals === null) {
    return fail("E_ARGS");
  }
  const iid = vals[0];
  const w = vals[1];
  const h = vals[2];
  if (iid < 1 || iid > store.MAX_ID || w < 1 || w > 2048 || h < 1 || h > 2048) {
    return fail("E_RANGE");
  }
  if (state.images.has(iid)) {
    return fail("E_DUP");
  }
  if (state.images.size >= store.MAX_IMAGES) {
    return fail("E_LIMIT");
  }
  hist.push(state);
  state.images.set(iid, { w: w, h: h });
  return ok();
}

function cmdFrame(state, hist, args) {
  const vals = parser.intArgs(args, 2);
  if (vals === null) {
    return fail("E_ARGS");
  }
  const fid = vals[0];
  const border = vals[1];
  if (fid < 1 || fid > store.MAX_ID || border < 0 || border > 64) {
    return fail("E_RANGE");
  }
  if (state.frames.has(fid)) {
    return fail("E_DUP");
  }
  if (state.frames.size >= store.MAX_FRAMES) {
    return fail("E_LIMIT");
  }
  hist.push(state);
  state.frames.set(fid, { border: border });
  return ok();
}

function cmdPlace(state, hist, args) {
  const vals = parser.intArgs(args, 7);
  if (vals === null) {
    return fail("E_ARGS");
  }
  const pid = vals[0];
  const iid = vals[1];
  const fid = vals[2];
  const x = vals[3];
  const y = vals[4];
  const w = vals[5];
  const h = vals[6];
  if (pid < 1 || pid > store.MAX_ID || iid < 1 || iid > store.MAX_ID) {
    return fail("E_RANGE");
  }
  if (fid < 1 || fid > store.MAX_ID || w < 1 || w > 2048 || h < 1 || h > 2048) {
    return fail("E_RANGE");
  }
  if (!state.hasCanvas()) {
    return fail("E_NO_CANVAS");
  }
  if (!state.images.has(iid)) {
    return fail("E_NO_IMAGE");
  }
  if (!state.frames.has(fid)) {
    return fail("E_NO_FRAME");
  }
  if (state.places.has(pid)) {
    return fail("E_DUP");
  }
  if (state.places.size >= store.MAX_PLACEMENTS) {
    return fail("E_LIMIT");
  }
  if (!fits(state, x, y, w, h)) {
    return fail("E_RANGE");
  }
  hist.push(state);
  state.places.set(pid, {
    pid: pid,
    iid: iid,
    fid: fid,
    x: x,
    y: y,
    w: w,
    h: h,
  });
  return ok();
}

function cmdGeom(state, hist, args) {
  const vals = parser.intArgs(args, 5);
  if (vals === null) {
    return fail("E_ARGS");
  }
  const pid = vals[0];
  const x = vals[1];
  const y = vals[2];
  const w = vals[3];
  const h = vals[4];
  if (pid < 1 || pid > store.MAX_ID || w < 1 || w > 2048 || h < 1 || h > 2048) {
    return fail("E_RANGE");
  }
  if (!state.hasCanvas()) {
    return fail("E_NO_CANVAS");
  }
  const place = state.places.get(pid);
  if (place === undefined) {
    return fail("E_NO_PLACEMENT");
  }
  if (!fits(state, x, y, w, h)) {
    return fail("E_RANGE");
  }
  hist.push(state);
  place.x = x;
  place.y = y;
  place.w = w;
  place.h = h;
  return ok();
}

function cmdDrop(state, hist, args) {
  const vals = parser.intArgs(args, 1);
  if (vals === null) {
    return fail("E_ARGS");
  }
  const pid = vals[0];
  if (pid < 1 || pid > store.MAX_ID) {
    return fail("E_RANGE");
  }
  if (!state.places.has(pid)) {
    return fail("E_NO_PLACEMENT");
  }
  hist.push(state);
  state.places.delete(pid);
  return ok();
}

function cmdUndo(state, hist, args) {
  if (args.length !== 0) {
    return fail("E_ARGS");
  }
  const snapshot = hist.last();
  if (snapshot === null) {
    return fail("E_NO_UNDO");
  }
  hist.pop();
  state.restore(snapshot);
  return ok();
}

module.exports = { cmdCanvas, cmdImage, cmdFrame, cmdPlace, cmdGeom, cmdDrop, cmdUndo, fits };
