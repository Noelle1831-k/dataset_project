"use strict";

const { clamp, inRange, parseUint, validId } = require("./parser");
const { Layer, checksum } = require("./store");
const { err } = require("./analytics");

const MODES = ["mix", "add", "sub", "mul"];

function noiseDelta(seed, x, y, scale, intensity) {
  let h = (Math.imul(seed, 1103515245) + Math.imul(x, 73856093) +
    Math.imul(y, 19349663) + Math.imul(scale, 83492791)) >>> 0;
  h = (h ^ (h >>> 13)) >>> 0;
  h = Math.imul(h, 1274126177) >>> 0;
  h = (h ^ (h >>> 16)) >>> 0;
  const span = 2 * intensity + 1;
  return (h % span) - intensity;
}

function doLayer(store, history, args) {
  if (args.length !== 4) {
    return err("BADARGS");
  }
  const id = args[0];
  const width = parseUint(args[1]);
  const height = parseUint(args[2]);
  const seed = parseUint(args[3]);
  if (!validId(id)) {
    return err("BADARGS");
  }
  if (!inRange(width, 1, 64) || !inRange(height, 1, 64)) {
    return err("RANGE");
  }
  if (!inRange(seed, 0, 999999)) {
    return err("RANGE");
  }
  if (store.has(id)) {
    return err("EXISTS");
  }
  store.add(new Layer(id, width, height, seed));
  history.record(id, null);
  return "OK LAYER " + [id, width, height, seed].join(" ");
}

function doSet(store, history, args) {
  if (args.length !== 4) {
    return err("BADARGS");
  }
  const id = args[0];
  const x = parseUint(args[1]);
  const y = parseUint(args[2]);
  const value = parseUint(args[3]);
  const layer = store.get(id);
  if (layer === undefined) {
    return err("NOENT");
  }
  if (!inRange(x, 0, layer.w - 1) || !inRange(y, 0, layer.h - 1)) {
    return err("RANGE");
  }
  if (!inRange(value, 0, 255)) {
    return err("RANGE");
  }
  history.record(id, layer.clone());
  layer.put(x, y, value);
  return "OK SET " + [id, x, y, value].join(" ");
}

function doFill(store, history, args) {
  if (args.length !== 6) {
    return err("BADARGS");
  }
  const id = args[0];
  const x = parseUint(args[1]);
  const y = parseUint(args[2]);
  const fw = parseUint(args[3]);
  const fh = parseUint(args[4]);
  const value = parseUint(args[5]);
  const layer = store.get(id);
  if (layer === undefined) {
    return err("NOENT");
  }
  if (!inRange(x, 0, 63) || !inRange(y, 0, 63)) {
    return err("RANGE");
  }
  if (!inRange(fw, 1, 64) || !inRange(fh, 1, 64)) {
    return err("RANGE");
  }
  if (!inRange(value, 0, 255)) {
    return err("RANGE");
  }
  if (x >= layer.w || y >= layer.h) {
    return err("RANGE");
  }
  const xEnd = Math.min(x + fw, layer.w);
  const yEnd = Math.min(y + fh, layer.h);
  history.record(id, layer.clone());
  let changed = 0;
  for (let row = y; row < yEnd; row += 1) {
    for (let col = x; col < xEnd; col += 1) {
      layer.put(col, row, value);
      changed += 1;
    }
  }
  return "OK FILL " + [id, changed].join(" ");
}

function doNoise(store, history, args) {
  if (args.length !== 3) {
    return err("BADARGS");
  }
  const id = args[0];
  const scale = parseUint(args[1]);
  const intensity = parseUint(args[2]);
  const layer = store.get(id);
  if (layer === undefined) {
    return err("NOENT");
  }
  if (!inRange(scale, 1, 16) || !inRange(intensity, 0, 64)) {
    return err("RANGE");
  }
  history.record(id, layer.clone());
  let changed = 0;
  for (let row = 0; row < layer.h; row += 1) {
    for (let col = 0; col < layer.w; col += 1) {
      const delta = noiseDelta(layer.seed, col, row, scale, intensity);
      const before = layer.get(col, row);
      const after = clamp(before + delta, 0, 255);
      if (after !== before) {
        changed += 1;
      }
      layer.put(col, row, after);
    }
  }
  return "OK NOISE " + [id, changed, checksum(layer)].join(" ");
}

function blendValue(mode, base, other, alpha) {
  if (mode === "mix") {
    return Math.floor((base * (1000 - alpha) + other * alpha) / 1000);
  }
  if (mode === "add") {
    return clamp(base + Math.floor(other * alpha / 1000), 0, 255);
  }
  if (mode === "sub") {
    return clamp(base - Math.floor(other * alpha / 1000), 0, 255);
  }
  const product = Math.floor(base * other / 255);
  return Math.floor((base * (1000 - alpha) + product * alpha) / 1000);
}

function doBlend(store, history, args) {
  if (args.length !== 4) {
    return err("BADARGS");
  }
  const id = args[0];
  const mode = args[1];
  const srcId = args[2];
  const alpha = parseUint(args[3]);
  const layer = store.get(id);
  if (layer === undefined) {
    return err("NOENT");
  }
  if (!MODES.includes(mode)) {
    return err("MODE");
  }
  const other = store.get(srcId);
  if (other === undefined) {
    return err("NOENT");
  }
  if (other.w !== layer.w || other.h !== layer.h) {
    return err("DIM");
  }
  if (!inRange(alpha, 0, 1000)) {
    return err("RANGE");
  }
  history.record(id, layer.clone());
  const right = other.pixels.slice();
  for (let i = 0; i < layer.pixels.length; i += 1) {
    layer.pixels[i] = blendValue(mode, layer.pixels[i], right[i], alpha);
  }
  return "OK BLEND " + [id, mode, alpha, checksum(layer)].join(" ");
}

function doTile(store, history, args) {
  if (args.length !== 1) {
    return err("BADARGS");
  }
  const id = args[0];
  const layer = store.get(id);
  if (layer === undefined) {
    return err("NOENT");
  }
  history.record(id, layer.clone());
  const source = layer.pixels.slice();
  let changed = 0;
  for (let row = 0; row < layer.h; row += 1) {
    const up = (row - 1 + layer.h) % layer.h;
    const down = (row + 1) % layer.h;
    for (let col = 0; col < layer.w; col += 1) {
      const left = (col - 1 + layer.w) % layer.w;
      const right = (col + 1) % layer.w;
      let acc = source[row * layer.w + col] * 2;
      acc += source[row * layer.w + left] + source[row * layer.w + right];
      acc += source[up * layer.w + col] + source[down * layer.w + col];
      const fresh = Math.floor(acc / 6);
      if (fresh !== source[row * layer.w + col]) {
        changed += 1;
      }
      layer.put(col, row, fresh);
    }
  }
  return "OK TILE " + [id, changed, checksum(layer)].join(" ");
}

module.exports = { MODES, noiseDelta, doLayer, doSet, doFill, doNoise, blendValue, doBlend, doTile };
