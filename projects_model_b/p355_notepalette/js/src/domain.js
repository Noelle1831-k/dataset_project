"use strict";

const CATEGORIES = ["warm", "cool", "pastel", "neutral", "vivid"];
const LAYOUTS = ["grid", "row", "mosaic"];
const ROLES = ["base", "accent", "neutral"];

function hexToRgb(token) {
  return [
    parseInt(token.slice(0, 2), 16),
    parseInt(token.slice(2, 4), 16),
    parseInt(token.slice(4, 6), 16),
  ];
}

function rgbToHsv(r, g, b) {
  const mx = Math.max(r, g, b);
  const mn = Math.min(r, g, b);
  const delta = mx - mn;
  let hue = 0;
  if (delta !== 0) {
    if (mx === r) {
      let numerator = g - b;
      if (numerator < 0) numerator += 6 * delta;
      hue = Math.floor((60 * numerator) / delta);
    } else if (mx === g) {
      hue = Math.floor((60 * (2 * delta + b - r)) / delta);
    } else {
      hue = Math.floor((60 * (4 * delta + r - g)) / delta);
    }
    hue %= 360;
  }
  const sat = mx === 0 ? 0 : Math.floor((delta * 10000) / mx);
  const val = Math.floor((mx * 10000) / 255);
  return [hue, sat, val];
}

function luminance(r, g, b) {
  return Math.floor((299 * r + 587 * g + 114 * b) / 1000);
}

function createColor(token, role, note) {
  const [r, g, b] = hexToRgb(token);
  const [hue, sat, val] = rgbToHsv(r, g, b);
  return { hex: token, role, note, hue, sat, val, lum: luminance(r, g, b) };
}

function newPalette(pid, name, category, layout) {
  return { pid, name, category, layout, colors: [] };
}

function copyColors(colors) {
  return colors.slice();
}

module.exports = { CATEGORIES, LAYOUTS, ROLES, hexToRgb, rgbToHsv, luminance, createColor, newPalette, copyColors };
