"use strict";

const MIN_DIM = 1;
const MAX_DIM = 64;

function clamp(value, low = 0, high = 255) {
  if (value < low) return low;
  if (value > high) return high;
  return value;
}

function truncDiv(a, b) {
  return a >= 0 ? Math.floor(a / b) : -Math.floor(-a / b);
}

function generatePixels(width, height, seed) {
  const pixels = [];
  for (let y = 0; y < height; y += 1) {
    for (let x = 0; x < width; x += 1) {
      pixels.push((seed * 37 + y * 53 + x * 71 + x * y * 13) & 255);
    }
  }
  return pixels;
}

function buildImage(imageId, width, height, seed) {
  if (width < MIN_DIM || width > MAX_DIM || height < MIN_DIM || height > MAX_DIM) {
    return null;
  }
  if (seed < 0 || seed > 64) return null;
  return { id: imageId, w: width, h: height, px: generatePixels(width, height, seed) };
}

function cloneImage(image) {
  return { id: image.id, w: image.w, h: image.h, px: image.px.slice() };
}

function pixelChecksum(image) {
  let total = 0;
  for (let index = 0; index < image.px.length; index += 1) {
    total += image.px[index] * ((index % 11) + 1);
  }
  return total;
}

module.exports = { buildImage, clamp, cloneImage, pixelChecksum, truncDiv };
