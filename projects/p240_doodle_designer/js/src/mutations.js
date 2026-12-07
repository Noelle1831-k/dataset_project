"use strict";

const store = require("./store");
const history = require("./history");

function addLayer(doodle, layerId, name) {
  if (doodle.findLayer(layerId) !== null) {
    return "LAYER";
  }
  if (doodle.layers.length >= store.MAX_LAYERS) {
    return "RANGE";
  }
  history.remember(doodle);
  doodle.layers.push(new store.Layer(layerId, name));
  return null;
}

function moveLayer(doodle, layerId, position) {
  const index = doodle.layerIndex(layerId);
  if (index < 0) {
    return "LAYER";
  }
  if (position < 1 || position > doodle.layers.length) {
    return "RANGE";
  }
  history.remember(doodle);
  const moved = doodle.layers[index];
  doodle.layers.splice(index, 1);
  doodle.layers.splice(position - 1, 0, moved);
  return null;
}

function dropLayer(doodle, layerId) {
  const index = doodle.layerIndex(layerId);
  if (index < 0) {
    return "LAYER";
  }
  history.remember(doodle);
  doodle.layers.splice(index, 1);
  doodle.strokes = doodle.strokes.filter((stroke) => stroke.layer !== layerId);
  return null;
}

function drawStroke(doodle, strokeId, layerId, x1, y1, x2, y2, width, opacity, color) {
  if (doodle.findLayer(layerId) === null) {
    return "LAYER";
  }
  if (x1 < 0 || x1 >= doodle.width || x2 < 0 || x2 >= doodle.width) {
    return "RANGE";
  }
  if (y1 < 0 || y1 >= doodle.height || y2 < 0 || y2 >= doodle.height) {
    return "RANGE";
  }
  const existing = doodle.findStroke(strokeId);
  if (existing === null && doodle.strokes.length >= store.MAX_STROKES) {
    return "RANGE";
  }
  history.remember(doodle);
  const area = (Math.abs(x2 - x1) + 1) * (Math.abs(y2 - y1) + 1);
  const ink = Math.floor(area * width * opacity / 10000);
  if (existing === null) {
    doodle.strokes.push(new store.Stroke(
      strokeId, layerId, x1, y1, x2, y2, width, opacity, color, ink));
  } else {
    existing.layer = layerId;
    existing.x1 = x1;
    existing.y1 = y1;
    existing.x2 = x2;
    existing.y2 = y2;
    existing.width = width;
    existing.opacity = opacity;
    existing.color = color;
    existing.ink = ink;
  }
  return null;
}

function eraseStroke(doodle, strokeId) {
  let index = 0;
  while (index < doodle.strokes.length) {
    if (doodle.strokes[index].id === strokeId) {
      break;
    }
    index += 1;
  }
  if (index === doodle.strokes.length) {
    return "STROKE";
  }
  history.remember(doodle);
  doodle.strokes.splice(index, 1);
  return null;
}

module.exports = { addLayer, moveLayer, dropLayer, drawStroke, eraseStroke };
