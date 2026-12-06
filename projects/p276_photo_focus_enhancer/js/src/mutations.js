"use strict";

const parser = require("./parser");
const storeModule = require("./store");
const history = require("./history");

function loadImage(store, ident, w, h, seed) {
  if (!parser.validId(ident)) {
    return "ERR BAD_ID";
  }
  if (w < 1 || h < 1 || w > 64 || h > 64 || w * h > storeModule.MAX_PIXELS) {
    return "ERR SIZE";
  }
  if (seed < 0 || seed > 1000000000) {
    return "ERR SEED";
  }
  const problem = store.create(ident, w, h, seed);
  if (problem !== null) {
    return "ERR " + problem;
  }
  return "OK " + ident + " " + w + " " + h;
}

function setPixel(store, ident, x, y, value) {
  const image = store.get(ident);
  if (image === undefined) {
    return "ERR NO_IMAGE";
  }
  if (x < 0 || x >= image.w || y < 0 || y >= image.h) {
    return "ERR RANGE";
  }
  if (value < 0 || value > 255) {
    return "ERR VALUE";
  }
  if (image.history.length >= storeModule.MAX_HISTORY) {
    return "ERR HISTORY";
  }
  const index = image.index(x, y);
  const old = image.pixels[index];
  history.pushSnapshot(image);
  image.pixels[index] = value;
  return "OK " + ident + " " + x + " " + y + " " + old + " " + value;
}

function buildIntegral(pixels, w, h) {
  const stride = w + 1;
  const prefix = new Array(stride * (h + 1)).fill(0);
  for (let y = 1; y <= h; y += 1) {
    let rowTotal = 0;
    for (let x = 1; x <= w; x += 1) {
      rowTotal += pixels[(y - 1) * w + (x - 1)];
      prefix[y * stride + x] = prefix[(y - 1) * stride + x] + rowTotal;
    }
  }
  return prefix;
}

function squareSum(prefix, stride, x0, y0, x1, y1) {
  return prefix[(y1 + 1) * stride + (x1 + 1)]
    - prefix[y0 * stride + (x1 + 1)]
    - prefix[(y1 + 1) * stride + x0]
    + prefix[y0 * stride + x0];
}

function enhanceImage(store, ident, radius, strength) {
  const image = store.get(ident);
  if (image === undefined) {
    return "ERR NO_IMAGE";
  }
  if (radius < 1 || radius > 3) {
    return "ERR RADIUS";
  }
  if (strength < 0 || strength > 400) {
    return "ERR STRENGTH";
  }
  if (strength > 0 && image.history.length >= storeModule.MAX_HISTORY) {
    return "ERR HISTORY";
  }
  const pixels = image.pixels;
  const width = image.w;
  const height = image.h;
  const prefix = buildIntegral(pixels, width, height);
  const stride = width + 1;
  const enhanced = [];
  let changed = 0;
  for (let y = 0; y < height; y += 1) {
    for (let x = 0; x < width; x += 1) {
      const x0 = Math.max(0, x - radius);
      const y0 = Math.max(0, y - radius);
      const x1 = Math.min(width - 1, x + radius);
      const y1 = Math.min(height - 1, y + radius);
      const count = (x1 - x0 + 1) * (y1 - y0 + 1);
      const total = squareSum(prefix, stride, x0, y0, x1, y1);
      const average = Math.floor(total / count);
      const old = pixels[y * width + x];
      const delta = old - average;
      let adjust = 0;
      if (delta >= 0) {
        adjust = Math.floor((delta * strength) / 100);
      } else {
        adjust = -Math.floor(((-delta) * strength) / 100);
      }
      let value = old + adjust;
      if (value < 0) {
        value = 0;
      } else if (value > 255) {
        value = 255;
      }
      if (value !== old) {
        changed += 1;
      }
      enhanced.push(value);
    }
  }
  if (strength > 0) {
    history.pushSnapshot(image);
  }
  image.pixels = enhanced;
  let total = 0;
  for (const value of enhanced) {
    total += value;
  }
  return "OK " + ident + " " + changed + " " + total;
}

module.exports = { loadImage, setPixel, buildIntegral, squareSum, enhanceImage };
