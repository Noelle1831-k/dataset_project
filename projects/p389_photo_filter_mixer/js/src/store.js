"use strict";

const MAX_IMAGES = 32;
const MAX_FILTERS = 64;
const MAX_PIXELS = 1024;

class Image {
  constructor(iid, w, h, seed) {
    this.id = iid;
    this.w = w;
    this.h = h;
    this.n = w * h;
    this.rev = 0;
    this.px = makePixels(this.n, seed);
    this.history = [];
  }
}

class Filter {
  constructor(fid, op, a, b, c, refs) {
    this.id = fid;
    this.op = op;
    this.a = a;
    this.b = b;
    this.c = c;
    this.refs = refs;
  }
}

function makePixels(n, seed) {
  let state = seed & 0x7fffffff;
  const buf = [];
  let i = 0;
  const total = n * 3;
  while (i < total) {
    state = (Math.imul(state, 1103515245) + 12345) & 0x7fffffff;
    buf.push((state >> 16) & 0xff);
    i += 1;
  }
  return buf;
}

class Store {
  constructor() {
    this.images = new Map();
    this.imageOrder = [];
    this.filters = new Map();
    this.filterOrder = [];
  }

  findImage(iid) {
    if (!this.images.has(iid)) {
      return null;
    }
    return this.images.get(iid);
  }

  findFilter(fid) {
    if (!this.filters.has(fid)) {
      return null;
    }
    return this.filters.get(fid);
  }

  addImage(img) {
    this.images.set(img.id, img);
    this.imageOrder.push(img.id);
  }

  addFilter(filt) {
    this.filters.set(filt.id, filt);
    this.filterOrder.push(filt.id);
  }
}

module.exports = { MAX_IMAGES, MAX_FILTERS, MAX_PIXELS, Image, Filter, Store, makePixels };
