"use strict";

const MAX_IMAGES = 32;
const MAX_DIM = 64;
const MAX_PIXELS = 4096;
const MAX_HISTORY = 1000;

class Image {
  constructor(ident, w, h, seed) {
    this.ident = ident;
    this.w = w;
    this.h = h;
    this.seed = seed;
    this.pixels = buildPixels(w, h, seed);
    this.history = [];
  }

  index(x, y) {
    return y * this.w + x;
  }
}

function buildPixels(w, h, seed) {
  const pixels = [];
  const base = (seed % 256) * 73 + 19;
  for (let y = 0; y < h; y += 1) {
    for (let x = 0; x < w; x += 1) {
      const value = (base + (y * w + x) * 37) % 256;
      pixels.push(value);
    }
  }
  return pixels;
}

class Store {
  constructor() {
    this.images = new Map();
  }

  count() {
    return this.images.size;
  }

  get(ident) {
    return this.images.get(ident);
  }

  create(ident, w, h, seed) {
    if (this.images.has(ident)) {
      return "EXISTS";
    }
    if (this.images.size >= MAX_IMAGES) {
      return "CAPACITY";
    }
    this.images.set(ident, new Image(ident, w, h, seed));
    return null;
  }

  ids() {
    return Array.from(this.images.keys());
  }
}

module.exports = { Image, Store, buildPixels, MAX_IMAGES, MAX_DIM, MAX_PIXELS, MAX_HISTORY };
