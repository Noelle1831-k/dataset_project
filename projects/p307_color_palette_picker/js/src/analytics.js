"use strict";

const { formatHex, truncDiv } = require("./parser");

const SCHEMES = ["comp", "analog", "triad"];

function luminance(color) {
  return truncDiv(299 * color[0] + 587 * color[1] + 114 * color[2], 1000);
}

function rgbToHsv(color) {
  const r = color[0];
  const g = color[1];
  const b = color[2];
  let mx = r;
  if (g > mx) {
    mx = g;
  }
  if (b > mx) {
    mx = b;
  }
  let mn = r;
  if (g < mn) {
    mn = g;
  }
  if (b < mn) {
    mn = b;
  }
  const delta = mx - mn;
  let hue = 0;
  if (delta === 0) {
    hue = 0;
  } else if (mx === r) {
    hue = truncDiv(60 * (g - b), delta);
  } else if (mx === g) {
    hue = 120 + truncDiv(60 * (b - r), delta);
  } else {
    hue = 240 + truncDiv(60 * (r - g), delta);
  }
  while (hue < 0) {
    hue += 360;
  }
  hue %= 360;
  const sat = mx === 0 ? 0 : truncDiv(delta * 100, mx);
  return [hue, sat, mx];
}

function hsvToRgb(hue, sat, val) {
  const h = ((hue % 360) + 360) % 360;
  if (sat <= 0) {
    return [val, val, val];
  }
  let saturation = sat;
  if (saturation > 100) {
    saturation = 100;
  }
  const mx = val;
  const mn = truncDiv(mx * (100 - saturation), 100);
  const delta = mx - mn;
  const sector = Math.floor(h / 60);
  const frac = h % 60;
  const rise = truncDiv(delta * frac, 60);
  const fall = truncDiv(delta * (60 - frac), 60);
  if (sector === 0) {
    return [mx, mn + rise, mn];
  }
  if (sector === 1) {
    return [mn + fall, mx, mn];
  }
  if (sector === 2) {
    return [mn, mx, mn + rise];
  }
  if (sector === 3) {
    return [mn, mn + fall, mx];
  }
  if (sector === 4) {
    return [mn + rise, mn, mx];
  }
  return [mx, mn, mn + fall];
}

function harmonyColors(scheme, base) {
  const triple = rgbToHsv(base);
  const hue = triple[0];
  const sat = triple[1];
  const val = triple[2];
  if (scheme === "comp") {
    const partner = (hue + 180) % 360;
    const shade = truncDiv(val * 70, 100);
    return [hsvToRgb(hue, sat, val), hsvToRgb(partner, sat, val), hsvToRgb(partner, sat, shade)];
  }
  if (scheme === "analog") {
    return [hsvToRgb(hue - 30, sat, val), hsvToRgb(hue, sat, val), hsvToRgb(hue + 30, sat, val)];
  }
  return [hsvToRgb(hue, sat, val), hsvToRgb(hue + 120, sat, val), hsvToRgb(hue + 240, sat, val)];
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return truncDiv(ordered[mid - 1] + ordered[mid], 2);
}

function statsLine(store) {
  const lums = [];
  let total = 0;
  for (const record of store.allPhotos()) {
    for (const color of record.colors) {
      const value = luminance(color);
      lums.push(value);
      total += value;
    }
  }
  const colors = lums.length;
  const mean = colors === 0 ? 0 : truncDiv(total, colors);
  const median = medianOf(lums);
  return "STATS photos=" + String(store.photoCount()) + " colors=" + String(colors) +
    " palettes=" + String(store.paletteCount()) + " mean_lum=" + String(mean) +
    " median_lum=" + String(median);
}

function harmonyLines(scheme, colors) {
  const lines = ["HARMONY " + scheme + " " + String(colors.length)];
  for (const color of colors) {
    lines.push(formatHex(color));
  }
  return lines;
}

module.exports = { SCHEMES, luminance, rgbToHsv, hsvToRgb, harmonyColors, medianOf, statsLine, harmonyLines };
