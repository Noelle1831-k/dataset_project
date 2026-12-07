// State transitions: create, move, resize and delete with validation.

const { inRange, validateBox } = require("./parser");
const { Tile } = require("./store");

const BORDER_MAX = 64;
const TONE_MAX = 255;
const Z_MAX = 999;

function checkDomain(w, h, border, tone, z) {
  if (w < 1 || h < 1) {
    return "RANGE";
  }
  if (!inRange(border, 0, BORDER_MAX)) {
    return "RANGE";
  }
  if (!inRange(tone, 0, TONE_MAX)) {
    return "RANGE";
  }
  if (!inRange(z, 0, Z_MAX)) {
    return "RANGE";
  }
  return "OK";
}

function doCreate(state, args) {
  const tid = args[0];
  const x = args[1];
  const y = args[2];
  const w = args[3];
  const h = args[4];
  const z = args[5];
  const border = args[6];
  const tone = args[7];
  let code = checkDomain(w, h, border, tone, z);
  if (code !== "OK") {
    return code;
  }
  code = validateBox(x, y, w, h, state.cw, state.ch);
  if (code !== "OK") {
    return code;
  }
  if (state.has(tid)) {
    return "DUP";
  }
  const tile = new Tile(tid, x, y, w, h, z, border, tone);
  state.addTile(tile);
  return "OK";
}

function doMove(state, args) {
  const tid = args[0];
  const tile = state.get(tid);
  if (tile === null) {
    return "ID";
  }
  const code = validateBox(args[1], args[2], tile.w, tile.h, state.cw, state.ch);
  if (code !== "OK") {
    return code;
  }
  tile.x = args[1];
  tile.y = args[2];
  return "OK";
}

function doResize(state, args) {
  const tid = args[0];
  const w = args[1];
  const h = args[2];
  const border = args[3];
  if (w < 1 || h < 1) {
    return "RANGE";
  }
  if (!inRange(border, 0, BORDER_MAX)) {
    return "RANGE";
  }
  const tile = state.get(tid);
  if (tile === null) {
    return "ID";
  }
  const code = validateBox(tile.x, tile.y, w, h, state.cw, state.ch);
  if (code !== "OK") {
    return code;
  }
  tile.w = w;
  tile.h = h;
  tile.border = border;
  return "OK";
}

function doDelete(state, args) {
  const tid = args[0];
  if (!state.has(tid)) {
    return "ID";
  }
  state.dropTile(tid);
  return "OK";
}

function doCanvas(state, args) {
  const w = args[0];
  const h = args[1];
  if (!inRange(w, 1, 20000) || !inRange(h, 1, 20000)) {
    return "RANGE";
  }
  if (state.count() > 0) {
    return "STATE";
  }
  state.cw = w;
  state.ch = h;
  return "OK";
}

function snapshot(state, tid) {
  const tile = state.get(tid);
  if (tile === null) {
    return null;
  }
  return tile.clone();
}

module.exports = { BORDER_MAX, TONE_MAX, Z_MAX, checkDomain, doCreate, doMove, doResize, doDelete, doCanvas, snapshot };
