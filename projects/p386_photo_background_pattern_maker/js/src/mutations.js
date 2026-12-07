"use strict";

const analytics = require("./analytics");
const history = require("./history");
const parser = require("./parser");
const query = require("./query");
const store = require("./store");

function checkRange(value, low, high) {
  if (value === null) {
    return "ERR ARG";
  }
  if (value < low || value > high) {
    return "ERR RANGE";
  }
  return null;
}

function cmdInit(app, toks) {
  if (toks.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const w = parser.parseInteger(toks[1]);
  const h = parser.parseInteger(toks[2]);
  let bad = checkRange(w, 1, 4096);
  if (bad !== null) {
    return [bad];
  }
  bad = checkRange(h, 1, 4096);
  if (bad !== null) {
    return [bad];
  }
  app.reset(w, h);
  return [`OK INIT ${w} ${h}`];
}

function cmdLayer(app, toks) {
  if (toks.length !== 7) {
    return ["ERR SYNTAX"];
  }
  if (!app.active) {
    return ["ERR STATE"];
  }
  const lid = parser.parseInteger(toks[1]);
  const style = parser.parseStyle(toks[2]);
  const color = parser.parseColor(toks[3]);
  const size = parser.parseInteger(toks[4]);
  const opacity = parser.parseInteger(toks[5]);
  const repeat = parser.parseInteger(toks[6]);
  const checks = [checkRange(lid, 1, 9999), checkRange(size, 1, 64),
    checkRange(opacity, 0, 10000), checkRange(repeat, 1, 16)];
  for (const bad of checks) {
    if (bad !== null) {
      return [bad];
    }
  }
  if (style < 0 || color === null) {
    return ["ERR ARG"];
  }
  if (app.findLayer(lid) >= 0) {
    return ["ERR DUP"];
  }
  if (app.layers.length >= store.MAX_LAYERS) {
    return ["ERR FULL"];
  }
  const layer = new store.Layer(lid, style, color, size, opacity, repeat);
  app.addLayer(layer);
  history.recordLayerAdd(app, layer);
  return [`OK LAYER ${lid} ${analytics.netArea(app, layer)}`];
}

function cmdElem(app, toks) {
  if (toks.length !== 7) {
    return ["ERR SYNTAX"];
  }
  if (!app.active) {
    return ["ERR STATE"];
  }
  const eid = parser.parseInteger(toks[1]);
  const lid = parser.parseInteger(toks[2]);
  const x = parser.parseInteger(toks[3]);
  const y = parser.parseInteger(toks[4]);
  const w = parser.parseInteger(toks[5]);
  const h = parser.parseInteger(toks[6]);
  let bad = checkRange(eid, 1, 99999);
  if (bad !== null) {
    return [bad];
  }
  if (lid === null) {
    return ["ERR ARG"];
  }
  if (app.findLayer(lid) < 0) {
    return ["ERR NOENT"];
  }
  if (app.findElem(eid) >= 0) {
    return ["ERR DUP"];
  }
  const checks = [checkRange(x, 0, 4095), checkRange(y, 0, 4095),
    checkRange(w, 1, 4096), checkRange(h, 1, 4096)];
  for (const value of checks) {
    if (value !== null) {
      return [value];
    }
  }
  if (!query.fitsCanvas(app, x, y, w, h)) {
    return ["ERR RANGE"];
  }
  if (app.elems.length >= store.MAX_ELEMS) {
    return ["ERR FULL"];
  }
  const elem = new store.Elem(eid, lid, x, y, w, h);
  app.addElem(elem);
  history.recordElemAdd(app, elem);
  return [`OK ELEM ${eid}`];
}

function cmdMove(app, toks) {
  if (toks.length !== 4) {
    return ["ERR SYNTAX"];
  }
  if (!app.active) {
    return ["ERR STATE"];
  }
  const eid = parser.parseInteger(toks[1]);
  const x = parser.parseInteger(toks[2]);
  const y = parser.parseInteger(toks[3]);
  let bad = checkRange(eid, 1, 99999);
  if (bad !== null) {
    return [bad];
  }
  const idx = app.findElem(eid);
  if (idx < 0) {
    return ["ERR NOENT"];
  }
  const checks = [checkRange(x, 0, 4095), checkRange(y, 0, 4095)];
  for (const value of checks) {
    if (value !== null) {
      return [value];
    }
  }
  const elem = app.elems[idx];
  if (!query.fitsCanvas(app, x, y, elem.w, elem.h)) {
    return ["ERR RANGE"];
  }
  history.recordMove(app, elem, elem.x, elem.y);
  elem.x = x;
  elem.y = y;
  return [`OK MOVE ${eid}`];
}

function cmdDel(app, toks) {
  if (toks.length !== 3) {
    return ["ERR SYNTAX"];
  }
  if (!app.active) {
    return ["ERR STATE"];
  }
  const kind = toks[1];
  const eid = parser.parseInteger(toks[2]);
  if (kind !== "layer" && kind !== "elem") {
    return ["ERR ARG"];
  }
  const bad = checkRange(eid, 1, 99999);
  if (bad !== null) {
    return [bad];
  }
  if (kind === "elem") {
    const idx = app.findElem(eid);
    if (idx < 0) {
      return ["ERR NOENT"];
    }
    const elem = app.elems[idx];
    history.recordElemDel(app, elem, idx);
    app.removeElem(eid);
    return [`OK DEL elem ${eid} 1`];
  }
  const idx = app.findLayer(eid);
  if (idx < 0) {
    return ["ERR NOENT"];
  }
  const layer = app.layers[idx];
  const elems = query.elemsForLayer(app, eid);
  const positions = [];
  for (const elem of elems) {
    positions.push(app.findElem(elem.id));
  }
  history.recordLayerDel(app, layer, idx, elems, positions);
  const removed = app.removeLayer(eid);
  return [`OK DEL layer ${eid} ${removed}`];
}

module.exports = { checkRange, cmdInit, cmdLayer, cmdElem, cmdMove, cmdDel };
