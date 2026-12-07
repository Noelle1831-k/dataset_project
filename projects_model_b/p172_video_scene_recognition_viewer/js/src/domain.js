"use strict";

const MIN_START = 0;
const MAX_END = 1000000000;
const MIN_SCORE = 0;
const MAX_SCORE = 10000;
const OUTLIER_DISTANCE = 2000;

function buildScene(ident, start, end, score, label) {
  return { ident, start, end, score, label, duration: end - start };
}

function validateScene(scene) {
  if (scene.start < MIN_START || scene.end <= scene.start || scene.end > MAX_END) {
    return "RANGE";
  }
  if (scene.score < MIN_SCORE || scene.score > MAX_SCORE) {
    return "RANGE";
  }
  return null;
}

function sceneRecord(scene) {
  return [scene.start, scene.end, scene.score, scene.label];
}

function sceneFromRecord(ident, record) {
  return buildScene(ident, record[0], record[1], record[2], record[3]);
}

function scoreBand(score) {
  if (score >= 8500) {
    return "HIGH";
  }
  if (score >= 5000) {
    return "MEDIUM";
  }
  return "LOW";
}

module.exports = {
  MIN_START,
  MAX_END,
  MIN_SCORE,
  MAX_SCORE,
  OUTLIER_DISTANCE,
  buildScene,
  validateScene,
  sceneRecord,
  sceneFromRecord,
  scoreBand,
};
