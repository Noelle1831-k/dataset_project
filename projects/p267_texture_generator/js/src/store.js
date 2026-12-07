"use strict";

const MODULUS = 1000003;

class Layer {
  constructor(id, width, height, seed) {
    this.id = id;
    this.w = width;
    this.h = height;
    this.seed = seed;
    this.pixels = new Array(width * height).fill(0);
  }

  clone() {
    const copy = new Layer(this.id, this.w, this.h, this.seed);
    copy.pixels = this.pixels.slice();
    return copy;
  }

  inside(x, y) {
    return x >= 0 && x < this.w && y >= 0 && y < this.h;
  }

  get(x, y) {
    return this.pixels[y * this.w + x];
  }

  put(x, y, value) {
    this.pixels[y * this.w + x] = value;
  }
}

class Store {
  constructor() {
    this.layers = new Map();
    this.order = [];
  }

  has(id) {
    return this.layers.has(id);
  }

  get(id) {
    return this.layers.get(id);
  }

  add(layer) {
    this.layers.set(layer.id, layer);
    this.order.push(layer.id);
  }

  remove(id) {
    this.layers.delete(id);
    const at = this.order.indexOf(id);
    if (at >= 0) {
      this.order.splice(at, 1);
    }
  }

  count() {
    return this.order.length;
  }

  ids() {
    return this.order.slice();
  }
}

function checksum(layer) {
  let acc = 0;
  for (let index = 0; index < layer.pixels.length; index += 1) {
    acc = (acc * 131 + layer.pixels[index] + index) % MODULUS;
  }
  return acc;
}

function totals(layer) {
  let low = 255;
  let high = 0;
  let total = 0;
  for (const value of layer.pixels) {
    if (value < low) {
      low = value;
    }
    if (value > high) {
      high = value;
    }
    total += value;
  }
  return { low, high, total };
}

function distinctCount(layer) {
  const seen = new Set();
  for (const value of layer.pixels) {
    seen.add(value);
  }
  return seen.size;
}

module.exports = { MODULUS, Layer, Store, checksum, totals, distinctCount };
