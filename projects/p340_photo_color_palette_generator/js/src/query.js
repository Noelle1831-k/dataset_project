"use strict";

const parser = require("./parser");
const store = require("./store");

function red(packed) {
  return parser.channel(packed, 16);
}

function green(packed) {
  return parser.channel(packed, 8);
}

function blue(packed) {
  return parser.channel(packed, 0);
}

function binId(packed) {
  return (red(packed) >> 4) * 256 + (green(packed) >> 4) * 16 + (blue(packed) >> 4);
}

function occupiedBins(colors) {
  const seen = Object.create(null);
  let total = 0;
  for (let i = 0; i < colors.length; i += 1) {
    const key = binId(colors[i]);
    if (!(key in seen)) {
      seen[key] = 1;
      total += 1;
    }
  }
  return total;
}

function luminance(packed) {
  const r = red(packed);
  const g = green(packed);
  const b = blue(packed);
  return Math.floor((299 * r + 587 * g + 114 * b) / 1000);
}

function iterColors(image) {
  const colors = [];
  for (let i = 0; i < image.cells.length; i += 1) {
    if (image.cells[i] !== store.UNSET) {
      colors.push(image.cells[i]);
    }
  }
  return colors;
}

function distinctCount(colors) {
  const seen = Object.create(null);
  let total = 0;
  for (let i = 0; i < colors.length; i += 1) {
    const key = colors[i];
    if (!(key in seen)) {
      seen[key] = 1;
      total += 1;
    }
  }
  return total;
}

function channelTotals(colors) {
  const sums = [0, 0, 0];
  for (let i = 0; i < colors.length; i += 1) {
    sums[0] += red(colors[i]);
    sums[1] += green(colors[i]);
    sums[2] += blue(colors[i]);
  }
  return sums;
}

function luminanceRange(colors) {
  if (colors.length === 0) {
    return [-1, -1];
  }
  let low = luminance(colors[0]);
  let high = low;
  for (let i = 0; i < colors.length; i += 1) {
    const level = luminance(colors[i]);
    if (level < low) {
      low = level;
    }
    if (level > high) {
      high = level;
    }
  }
  return [low, high];
}

function rectScan(image, x0, y0, x1, y1) {
  const found = [];
  let y = y0;
  while (y <= y1) {
    let x = x0;
    while (x <= x1) {
      if (store.inBounds(image, x, y)) {
        const value = image.cells[store.cellIndex(image, x, y)];
        if (value !== store.UNSET) {
          found.push(value);
        }
      }
      x += 1;
    }
    y += 1;
  }
  return found;
}

function colorInRange(packed, bounds) {
  if (red(packed) < bounds[0] || red(packed) > bounds[1]) {
    return false;
  }
  if (green(packed) < bounds[2] || green(packed) > bounds[3]) {
    return false;
  }
  if (blue(packed) < bounds[4] || blue(packed) > bounds[5]) {
    return false;
  }
  return true;
}

module.exports = {
  red,
  green,
  blue,
  binId,
  occupiedBins,
  luminance,
  iterColors,
  distinctCount,
  channelTotals,
  luminanceRange,
  rectScan,
  colorInRange,
};
