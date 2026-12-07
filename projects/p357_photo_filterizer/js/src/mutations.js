"use strict";

// Filter state transitions: target colour maths, integer blending, invariant clamps.

const analytics = require("./analytics");
const history = require("./history");

const INTENSITY_MIN = 0;
const INTENSITY_MAX = 100;

function clamp8(value) {
  if (value < 0) {
    return 0;
  }
  if (value > 255) {
    return 255;
  }
  return value;
}

function blend(channel, target, intensity) {
  let weighted = (100 - intensity) * channel;
  weighted += intensity * target;
  return clamp8(Math.floor(weighted / 100));
}

function targetFor(name, red, green, blue) {
  if (name === "bw") {
    const tone = analytics.luma(red, green, blue);
    return [tone, tone, tone];
  }
  if (name === "sepia") {
    const sr = Math.floor((393 * red + 769 * green + 119 * blue) / 1000);
    const sg = Math.floor((196 * red + 687 * green + 169 * blue) / 1000);
    const sb = Math.floor((68 * red + 534 * green + 24 * blue) / 1000);
    return [sr, sg, sb];
  }
  if (name === "vintage") {
    const vr = Math.floor((85 * red + 15 * green) / 100) + 30;
    const vg = Math.floor((10 * red + 90 * green) / 100) + 10;
    const vb = Math.floor((20 * green + 80 * blue) / 100) + 25;
    return [vr, vg, vb];
  }
  if (name === "invert") {
    return [255 - red, 255 - green, 255 - blue];
  }
  if (name === "artistic") {
    const ar = Math.floor(blue / 64) * 64 + 32;
    const ag = Math.floor(red / 64) * 64 + 16;
    const ab = Math.floor(green / 64) * 64;
    return [ar, ag, ab];
  }
  return null;
}

function applyFilter(store, image, name, intensity) {
  const pushed = history.push(store, image);
  if (!pushed) {
    return "ERR HISTORY_FULL";
  }
  const pixels = image.pixels;
  for (let idx = 0; idx < image.count; idx += 1) {
    const base = idx * 3;
    const red = pixels[base];
    const green = pixels[base + 1];
    const blue = pixels[base + 2];
    const targets = targetFor(name, red, green, blue);
    if (targets === null) {
      return "ERR BAD_FILTER";
    }
    pixels[base] = blend(red, targets[0], intensity);
    pixels[base + 1] = blend(green, targets[1], intensity);
    pixels[base + 2] = blend(blue, targets[2], intensity);
  }
  image.lastFilter = name;
  image.applied += 1;
  const tone = analytics.meanLuma(image);
  return "OK FILTER " + image.ident + " " + name + " " + intensity + " " + tone;
}

module.exports = {
  INTENSITY_MIN: INTENSITY_MIN,
  INTENSITY_MAX: INTENSITY_MAX,
  clamp8: clamp8,
  blend: blend,
  targetFor: targetFor,
  applyFilter: applyFilter,
};
