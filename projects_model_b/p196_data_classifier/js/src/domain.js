"use strict";

function createSample(ident, label, x, y) {
  return { ident, label, x: Number(x), y: Number(y) };
}

function truncDiv(total, count) {
  const magnitude = Math.floor(Math.abs(total) / count);
  return total >= 0 ? magnitude : -magnitude;
}

function centroidOf(samples) {
  let sx = 0;
  let sy = 0;
  for (const item of samples) {
    sx += item.x;
    sy += item.y;
  }
  return { x: truncDiv(sx, samples.length), y: truncDiv(sy, samples.length) };
}

function squaredDistance(x1, y1, x2, y2) {
  const dx = x1 - x2;
  const dy = y1 - y2;
  return dx * dx + dy * dy;
}

function classNames(samples) {
  const labels = new Set();
  for (const item of samples) {
    labels.add(item.label);
  }
  return Array.from(labels).sort();
}

module.exports = { createSample, truncDiv, centroidOf, squaredDistance, classNames };
