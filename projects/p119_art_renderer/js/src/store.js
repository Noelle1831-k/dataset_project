"use strict";

const { clamp } = require("./parser");

const MAX_LAYERS = 64;
const MAX_DIM = 64;
const MAX_PIXELS = 4096;
const MAX_HISTORY = 256;
const SEED_MOD = 2147483647;
const SEED_MUL = 48271;
const PALETTES = ["MONO", "SEPIA", "COOL", "WARM"];

function idSeed(lid) {
  let seed = 7;
  for (const ch of lid) {
    seed = (seed * 131 + ch.charCodeAt(0)) % SEED_MOD;
  }
  return seed;
}

function seedPixels(lid, total, base, texture) {
  const amplitude = Math.floor(texture / 500);
  let seed = idSeed(lid);
  const pixels = [];
  for (let index = 0; index < total; index += 1) {
    seed = (seed * SEED_MUL) % SEED_MOD;
    const wave = (seed % 201) - 100;
    let delta = wave * amplitude;
    delta = delta >= 0 ? Math.floor(delta / 100) : -Math.floor(-delta / 100);
    pixels.push(clamp(base + delta, 0, 255));
  }
  return pixels;
}

class Layer {
  constructor(lid, w, h, base, texture, stroke) {
    this.lid = lid;
    this.w = w;
    this.h = h;
    this.base = base;
    this.texture = texture;
    this.stroke = stroke;
    this.palette = "MONO";
    this.pixels = seedPixels(lid, w * h, base, texture);
    this.edits = 0;
  }

  count() {
    return this.w * this.h;
  }

  clone() {
    const copy = Object.create(Layer.prototype);
    copy.lid = this.lid;
    copy.w = this.w;
    copy.h = this.h;
    copy.base = this.base;
    copy.texture = this.texture;
    copy.stroke = this.stroke;
    copy.palette = this.palette;
    copy.pixels = this.pixels.slice();
    copy.edits = this.edits;
    return copy;
  }
}

class Store {
  constructor() {
    this.layers = new Map();
    this.history = [];
  }

  get(lid) {
    if (!this.layers.has(lid)) {
      return null;
    }
    return this.layers.get(lid);
  }

  insert(layer) {
    this.layers.set(layer.lid, layer);
  }

  drop(lid) {
    if (!this.layers.has(lid)) {
      return false;
    }
    this.layers.delete(lid);
    return true;
  }

  size() {
    return this.layers.size;
  }

  record(kind, lid, layer) {
    const entry = { kind, lid, layer: layer === null ? null : layer.clone() };
    this.history.push(entry);
    while (this.history.length > MAX_HISTORY) {
      this.history.shift();
    }
    return entry;
  }

  restore(lid, layer) {
    if (layer === null) {
      this.drop(lid);
      return;
    }
    this.layers.set(lid, layer.clone());
  }

  historySize() {
    return this.history.length;
  }
}

module.exports = {
  MAX_LAYERS,
  MAX_DIM,
  MAX_PIXELS,
  MAX_HISTORY,
  PALETTES,
  idSeed,
  seedPixels,
  Layer,
  Store,
};
