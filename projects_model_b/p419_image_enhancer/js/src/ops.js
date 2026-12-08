"use strict";

const { clamp, truncDiv } = require("./domain");

function adjustPixels(image, brightness, contrast) {
  const pixels = [];
  for (const value of image.px) {
    const shifted = value + brightness + truncDiv((value - 128) * contrast, 100);
    pixels.push(clamp(shifted));
  }
  return { id: image.id, w: image.w, h: image.h, px: pixels };
}

function filterPixels(image, name) {
  const pixels = [];
  for (const value of image.px) {
    let result;
    if (name === "invert") {
      result = 255 - value;
    } else if (name === "solarize") {
      result = value >= 128 ? 255 - value : value;
    } else if (name === "posterize") {
      result = Math.floor(value / 32) * 32;
    } else {
      result = value >= 128 ? 255 : 0;
    }
    pixels.push(clamp(result));
  }
  return { id: image.id, w: image.w, h: image.h, px: pixels };
}

function cropImage(image, x, y, width, height) {
  const pixels = [];
  for (let row = y; row < y + height; row += 1) {
    const base = row * image.w;
    pixels.push(...image.px.slice(base + x, base + x + width));
  }
  return { id: image.id, w: width, h: height, px: pixels };
}

function resizeImage(image, width, height) {
  const pixels = [];
  for (let y = 0; y < height; y += 1) {
    const sourceY = Math.floor((y * image.h) / height);
    for (let x = 0; x < width; x += 1) {
      const sourceX = Math.floor((x * image.w) / width);
      pixels.push(image.px[sourceY * image.w + sourceX]);
    }
  }
  return { id: image.id, w: width, h: height, px: pixels };
}

function applyMode(image, mode, args) {
  if (mode === "adjust") return adjustPixels(image, args[0], args[1]);
  if (mode === "filter") return filterPixels(image, args[0]);
  if (mode === "crop") return cropImage(image, args[0], args[1], args[2], args[3]);
  if (mode === "resize") return resizeImage(image, args[0], args[1]);
  return null;
}

module.exports = { adjustPixels, filterPixels, cropImage, resizeImage, applyMode };
