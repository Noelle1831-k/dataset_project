"use strict";

// Photo canvas containers: deterministic pixel generation, lookup and capacity.

const MAX_IMAGES = 64;
const MAX_DIM = 64;
const CHANNELS = 3;

class Image {
  constructor(ident, width, height, seed) {
    this.ident = ident;
    this.width = width;
    this.height = height;
    this.count = width * height;
    this.pixels = new Array(this.count * CHANNELS).fill(0);
    this.lastFilter = "-";
    this.applied = 0;
    this.generate(seed);
  }

  generate(seed) {
    for (let idx = 0; idx < this.count; idx += 1) {
      const red = (idx * 37 + seed * 11) % 256;
      const green = (idx * 53 + seed * 17 + 7) % 256;
      const blue = (idx * 97 + seed * 23 + 13) % 256;
      const base = idx * CHANNELS;
      this.pixels[base] = red;
      this.pixels[base + 1] = green;
      this.pixels[base + 2] = blue;
    }
  }

  snapshot() {
    return {
      pixels: this.pixels.slice(),
      lastFilter: this.lastFilter,
      applied: this.applied,
    };
  }

  restore(snap) {
    this.pixels = snap.pixels.slice();
    this.lastFilter = snap.lastFilter;
    this.applied = snap.applied;
  }
}

class Store {
  constructor(capacity) {
    this.capacity = capacity === undefined ? MAX_IMAGES : capacity;
    this.items = new Map();
    this.history = new Map();
  }

  size() {
    return this.items.size;
  }

  has(ident) {
    return this.items.has(ident);
  }

  full() {
    return this.items.size >= this.capacity;
  }

  get(ident) {
    return this.items.get(ident);
  }

  add(ident, width, height, seed) {
    if (this.items.has(ident) || this.items.size >= this.capacity) {
      return null;
    }
    const image = new Image(ident, width, height, seed);
    this.items.set(ident, image);
    this.history.set(ident, []);
    return image;
  }

  ids() {
    const keys = Array.from(this.items.keys());
    keys.sort();
    return keys;
  }

  stack(ident) {
    return this.history.get(ident);
  }
}

module.exports = { Image: Image, Store: Store, MAX_IMAGES: MAX_IMAGES, MAX_DIM: MAX_DIM, CHANNELS: CHANNELS };
