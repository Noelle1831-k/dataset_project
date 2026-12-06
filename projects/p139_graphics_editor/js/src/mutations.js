"use strict";

const parser = require("./parser");
const storeModule = require("./store");

const MAX_ADJUST = 100;
const FILTERS = ["sharpen", "blur", "sepia", "invert"];

function scalePixels(pixels, newArea, oldArea) {
  if (oldArea <= 0 || newArea <= 0) {
    return 0;
  }
  const value = pixels * newArea;
  if (value < 0) {
    return 0;
  }
  return Math.floor(value / oldArea);
}

function makeLayer(store, ident, wTok, hTok) {
  if (store.has(ident)) {
    return "DUP";
  }
  const built = storeModule.buildLayer(ident, wTok, hTok);
  if (built.error !== null) {
    return built.error;
  }
  store.add(built.layer);
  return null;
}

function crop(store, ident, xTok, yTok, cwTok, chTok) {
  const layer = store.get(ident);
  if (layer === null) {
    return "NOENT";
  }
  const x = parser.parseRange(xTok, 0, parser.MAX_DIM);
  const y = parser.parseRange(yTok, 0, parser.MAX_DIM);
  const cw = parser.parseRange(cwTok, 1, parser.MAX_DIM);
  const ch = parser.parseRange(chTok, 1, parser.MAX_DIM);
  if (x === null || y === null || cw === null || ch === null) {
    return "RANGE";
  }
  if (x + cw > layer.w || y + ch > layer.h) {
    return "RANGE";
  }
  const oldArea = layer.w * layer.h;
  const oldRev = layer.rev;
  layer.pixels = scalePixels(layer.pixels, cw * ch, oldArea);
  layer.w = cw;
  layer.h = ch;
  if (oldRev > 1) {
    layer.parent = layer.id + "@" + String(oldRev);
  } else {
    layer.parent = "-";
  }
  layer.rev = oldRev + 1;
  return null;
}

function resize(store, ident, nwTok, nhTok) {
  const layer = store.get(ident);
  if (layer === null) {
    return "NOENT";
  }
  const nw = parser.parseRange(nwTok, 1, parser.MAX_DIM);
  const nh = parser.parseRange(nhTok, 1, parser.MAX_DIM);
  if (nw === null || nh === null) {
    return "RANGE";
  }
  const oldArea = layer.w * layer.h;
  layer.pixels = scalePixels(layer.pixels, nw * nh, oldArea);
  layer.w = nw;
  layer.h = nh;
  layer.rev += 1;
  return null;
}

function rotate(store, ident, degTok) {
  const layer = store.get(ident);
  if (layer === null) {
    return "NOENT";
  }
  const deg = parser.parseInteger(degTok);
  if (deg === null) {
    return "RANGE";
  }
  if (deg !== 0 && deg !== 90 && deg !== 180 && deg !== 270) {
    return "RANGE";
  }
  if (deg === 90 || deg === 270) {
    const oldW = layer.w;
    layer.w = layer.h;
    layer.h = oldW;
  }
  layer.angle = deg;
  layer.rev += 1;
  return null;
}

function adjust(store, ident, field, deltaTok) {
  const layer = store.get(ident);
  if (layer === null) {
    return "NOENT";
  }
  if (field !== "bright" && field !== "contrast") {
    return "BADARGS";
  }
  const delta = parser.parseRange(deltaTok, -MAX_ADJUST, MAX_ADJUST);
  if (delta === null) {
    return "RANGE";
  }
  if (field === "bright") {
    let target = layer.bright + delta;
    if (target > MAX_ADJUST) {
      target = MAX_ADJUST;
    }
    if (target < -MAX_ADJUST) {
      target = -MAX_ADJUST;
    }
    layer.bright = target;
  } else {
    let target = layer.contrast + delta;
    if (target > MAX_ADJUST) {
      target = MAX_ADJUST;
    }
    if (target < -MAX_ADJUST) {
      target = -MAX_ADJUST;
    }
    layer.contrast = target;
  }
  const nudge = Math.floor((Math.abs(delta) * layer.w) / 8);
  if (delta < 0) {
    layer.pixels += -nudge;
  } else {
    layer.pixels += nudge;
  }
  layer.rev += 1;
  return null;
}

function annotate(store, ident, tag, fontTok, shape) {
  const layer = store.get(ident);
  if (layer === null) {
    return "NOENT";
  }
  if (!parser.validToken(tag) || !parser.validToken(shape)) {
    return "BADARGS";
  }
  const font = parser.parseRange(fontTok, 1, 99);
  if (font === null) {
    return "RANGE";
  }
  layer.tag = tag;
  layer.font = font;
  layer.shape = shape;
  layer.rev += 1;
  return null;
}

function applyFilter(store, ident, kind) {
  const layer = store.get(ident);
  if (layer === null) {
    return "NOENT";
  }
  if (FILTERS.indexOf(kind) < 0) {
    return "BADARGS";
  }
  const area = layer.w * layer.h;
  if (kind === "sharpen") {
    layer.pixels += Math.floor(layer.pixels / 10) + 1;
  } else if (kind === "blur") {
    layer.pixels = Math.floor(layer.pixels / 3);
  } else if (kind === "sepia") {
    layer.pixels = Math.floor((layer.pixels * 3) / 2);
  } else {
    layer.pixels = area * 100 - layer.pixels;
    if (layer.pixels < 0) {
      layer.pixels = 0;
    }
  }
  layer.rev += 1;
  return null;
}

module.exports = {
  MAX_ADJUST,
  FILTERS,
  scalePixels,
  makeLayer,
  crop,
  resize,
  rotate,
  adjust,
  annotate,
  applyFilter,
};
