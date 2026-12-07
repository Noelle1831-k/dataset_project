"use strict";

const { hexRgb } = require("./lexer");

const MAX_COLORS = 128;
const MAX_PHOTOS = 128;
const MAX_TOTAL = 1000000000;
const MODE_DOMINANT = "dominant";
const MODE_COMPLEMENTARY = "complementary";

function createPhoto(id, name) {
  return { id, name, colors: new Map(), total: 0 };
}

function clonePhoto(photo) {
  const copy = createPhoto(photo.id, photo.name);
  copy.colors = new Map(photo.colors);
  copy.total = photo.total;
  return copy;
}

function addSamples(photo, code, amount) {
  photo.colors.set(code, (photo.colors.get(code) || 0) + amount);
  photo.total += amount;
}

function luminance(code) {
  const [r, g, b] = hexRgb(code);
  return Math.floor((299 * r + 587 * g + 114 * b) / 1000);
}

function hue(code) {
  const [r, g, b] = hexRgb(code);
  const high = Math.max(r, g, b);
  const low = Math.min(r, g, b);
  const delta = high - low;
  if (delta === 0) return 0;
  let result;
  if (high === r) {
    let num = g - b;
    if (num < 0) num += 6 * delta;
    result = Math.floor((num * 60) / delta);
  } else if (high === g) {
    result = Math.floor(((b - r + 2 * delta) * 60) / delta);
  } else {
    result = Math.floor(((r - g + 4 * delta) * 60) / delta);
  }
  return result >= 360 ? 0 : result;
}

function complement(code) {
  const [r, g, b] = hexRgb(code);
  const channel = (value) => (255 - value).toString(16).toUpperCase().padStart(2, "0");
  return channel(r) + channel(g) + channel(b);
}

function validMode(mode) {
  return mode === MODE_DOMINANT || mode === MODE_COMPLEMENTARY;
}

module.exports = {
  MAX_COLORS, MAX_PHOTOS, MAX_TOTAL, MODE_DOMINANT, MODE_COMPLEMENTARY,
  createPhoto, clonePhoto, addSamples, luminance, hue, complement, validMode,
};
