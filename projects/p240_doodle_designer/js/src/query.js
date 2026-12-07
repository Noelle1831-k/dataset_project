"use strict";

const parser = require("./parser");

function strokeLine(stroke) {
  return `STROKE ${stroke.id} layer=${stroke.layer} x1=${stroke.x1} ` +
    `y1=${stroke.y1} x2=${stroke.x2} y2=${stroke.y2} ` +
    `width=${stroke.width} opacity=${stroke.opacity} ` +
    `color=${parser.colorText(stroke.color)} ink=${stroke.ink}`;
}

function getStroke(doodle, strokeId) {
  const stroke = doodle.findStroke(strokeId);
  if (stroke === null) {
    return ["ERR STROKE"];
  }
  return [strokeLine(stroke)];
}

function layerView(doodle, layerId) {
  const index = doodle.layerIndex(layerId);
  if (index < 0) {
    return ["ERR LAYER"];
  }
  const layer = doodle.layers[index];
  const lines = [`LAYER ${layer.id} ${layer.name} ${index + 1}`];
  const selected = doodle.strokes.filter((stroke) => stroke.layer === layerId);
  selected.sort((a, b) => a.id - b.id);
  for (const stroke of selected) {
    lines.push(strokeLine(stroke));
  }
  return lines;
}

function listView(doodle) {
  const lines = [`LAYERS ${doodle.layers.length}`];
  let index = 0;
  const positions = {};
  while (index < doodle.layers.length) {
    const layer = doodle.layers[index];
    positions[layer.id] = index;
    lines.push(`L ${layer.id} ${index + 1} ${layer.name}`);
    index += 1;
  }
  lines.push(`STROKES ${doodle.strokes.length}`);
  const ordered = doodle.strokes.slice().sort((a, b) => {
    const pa = positions[a.layer] === undefined ? 9999 : positions[a.layer];
    const pb = positions[b.layer] === undefined ? 9999 : positions[b.layer];
    return pa === pb ? a.id - b.id : pa - pb;
  });
  for (const stroke of ordered) {
    lines.push(strokeLine(stroke));
  }
  return lines;
}

module.exports = { strokeLine, getStroke, layerView, listView };
