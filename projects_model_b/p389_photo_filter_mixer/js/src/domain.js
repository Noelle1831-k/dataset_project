"use strict";

const SCALE = 10000;
const MAX_LAYERS = 16;

function makeFilter(filterId, category, strengthBp, rShift, gShift, bShift) {
  return { filterId, category, strengthBp, rShift, gShift, bShift };
}

function cloneFilter(preset) {
  return makeFilter(preset.filterId, preset.category, preset.strengthBp,
    preset.rShift, preset.gShift, preset.bShift);
}

function makeImage(imageId, width, height, red, green, blue) {
  return { imageId, width, height, red, green, blue, revision: 0, layers: [] };
}

function cloneImage(image) {
  const copy = makeImage(image.imageId, image.width, image.height,
    image.red, image.green, image.blue);
  copy.revision = image.revision;
  copy.layers = image.layers.map((layer) => ({ filterId: layer.filterId, mixBp: layer.mixBp }));
  return copy;
}

function clampChannel(value) {
  if (value < 0) {
    return 0;
  }
  if (value > 255) {
    return 255;
  }
  return value;
}

function scaleSigned(value, basisPoints) {
  const product = value * basisPoints;
  if (product >= 0) {
    return Math.floor(product / SCALE);
  }
  return -Math.floor((-product + SCALE - 1) / SCALE);
}

function layerEffect(preset, mixBp) {
  const factor = Math.floor(preset.strengthBp * mixBp / SCALE);
  return [scaleSigned(preset.rShift, factor),
    scaleSigned(preset.gShift, factor),
    scaleSigned(preset.bShift, factor)];
}

function composeColor(image, presets) {
  let red = image.red;
  let green = image.green;
  let blue = image.blue;
  image.layers.forEach((layer) => {
    const preset = presets[layer.filterId];
    if (preset !== undefined) {
      const effect = layerEffect(preset, layer.mixBp);
      red += effect[0];
      green += effect[1];
      blue += effect[2];
    }
  });
  return [clampChannel(red), clampChannel(green), clampChannel(blue)];
}

function lumaOf(red, green, blue) {
  return Math.floor((299 * red + 587 * green + 114 * blue) / 1000);
}

module.exports = {
  SCALE,
  MAX_LAYERS,
  makeFilter,
  cloneFilter,
  makeImage,
  cloneImage,
  clampChannel,
  scaleSigned,
  layerEffect,
  composeColor,
  lumaOf,
};
