"use strict";

const MOTIFS = ["dot", "stripe", "wave", "grid"];
const BLENDS = ["normal", "multiply", "screen"];
const HIGH_SCORE = 3600;
const LOW_OPACITY = 1000;

function computeScore(scale, rotation, opacity, tiles) {
  return scale * 4 + Math.abs(rotation) * 2 + Math.floor(opacity / 50) + tiles * 25;
}

function alertLabel(score, opacity) {
  const labels = [];
  if (score >= HIGH_SCORE) labels.push("high_impact");
  if (opacity < LOW_OPACITY) labels.push("low_opacity");
  return labels.length ? labels.join("+") : "none";
}

function buildPattern(values) {
  return {
    pid: values.pid, motif: values.motif, scale: values.scale,
    rotation: values.rotation, opacity: values.opacity, blend: values.blend,
    tiles: values.tiles, rev: values.rev || 1,
    score: computeScore(values.scale, values.rotation, values.opacity, values.tiles),
  };
}

function revisePattern(current, changes) {
  const values = Object.assign({}, current, changes, { rev: current.rev + 1 });
  values.score = computeScore(values.scale, values.rotation, values.opacity, values.tiles);
  return values;
}

module.exports = { MOTIFS, BLENDS, HIGH_SCORE, LOW_OPACITY, computeScore, alertLabel, buildPattern, revisePattern };
