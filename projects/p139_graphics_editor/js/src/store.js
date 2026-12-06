"use strict";

const parser = require("./parser");

function makeRecord(ident, w, h) {
  return {
    id: ident,
    w: w,
    h: h,
    bright: 0,
    contrast: 0,
    pixels: w * h,
    rev: 1,
    parent: "-",
    tag: "-",
    font: 12,
    shape: "-",
    angle: 0,
  };
}

function cloneRecord(layer) {
  return {
    id: layer.id,
    w: layer.w,
    h: layer.h,
    bright: layer.bright,
    contrast: layer.contrast,
    pixels: layer.pixels,
    rev: layer.rev,
    parent: layer.parent,
    tag: layer.tag,
    font: layer.font,
    shape: layer.shape,
    angle: layer.angle,
  };
}

class Store {
  constructor() {
    this.layers = new Map();
    this.order = [];
  }

  reset() {
    this.layers = new Map();
    this.order = [];
  }

  count() {
    return this.order.length;
  }

  get(ident) {
    const layer = this.layers.get(ident);
    return layer === undefined ? null : layer;
  }

  has(ident) {
    return this.layers.has(ident);
  }

  add(layer) {
    if (this.layers.has(layer.id)) {
      return false;
    }
    this.layers.set(layer.id, layer);
    this.order.push(layer.id);
    return true;
  }

  remove(ident) {
    if (!this.layers.has(ident)) {
      return false;
    }
    this.layers.delete(ident);
    const keep = [];
    for (let i = 0; i < this.order.length; i += 1) {
      if (this.order[i] !== ident) {
        keep.push(this.order[i]);
      }
    }
    this.order = keep;
    return true;
  }

  all() {
    const out = [];
    for (let i = 0; i < this.order.length; i += 1) {
      const key = this.order[i];
      if (this.layers.has(key)) {
        out.push(this.layers.get(key));
      }
    }
    return out;
  }

  sortedAll() {
    const out = this.all();
    out.sort((a, b) => compareId(a.id, b.id));
    return out;
  }

  capture() {
    const frame = [];
    const items = this.all();
    for (let i = 0; i < items.length; i += 1) {
      frame.push(cloneRecord(items[i]));
    }
    return frame;
  }

  restore(frame) {
    this.reset();
    for (let i = 0; i < frame.length; i += 1) {
      this.add(cloneRecord(frame[i]));
    }
  }

  cloneLayer(ident) {
    const layer = this.get(ident);
    if (layer === null) {
      return null;
    }
    return cloneRecord(layer);
  }
}

function compareId(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function buildLayer(ident, wTok, hTok) {
  if (!parser.validId(ident)) {
    return { layer: null, error: "BADID" };
  }
  const w = parser.parseRange(wTok, 1, parser.MAX_DIM);
  const h = parser.parseRange(hTok, 1, parser.MAX_DIM);
  if (w === null || h === null) {
    return { layer: null, error: "RANGE" };
  }
  return { layer: makeRecord(ident, w, h), error: null };
}

function prefixMatch(value, prefix) {
  if (prefix === "-") {
    return true;
  }
  if (prefix.length > value.length) {
    return false;
  }
  return value.startsWith(prefix);
}

module.exports = {
  makeRecord,
  cloneRecord,
  Store,
  compareId,
  buildLayer,
  prefixMatch,
};
