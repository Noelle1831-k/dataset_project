"use strict";

function sourcePoint(tx, ty, sw, sh, rot) {
  if (rot === 0) {
    return [tx, ty];
  }
  if (rot === 90) {
    return [ty, sh - 1 - tx];
  }
  if (rot === 180) {
    return [sw - 1 - tx, sh - 1 - ty];
  }
  return [sw - 1 - ty, tx];
}

function patternExtent(pattern, scale, rot) {
  const sw = pattern.width * scale;
  const sh = pattern.height * scale;
  if (rot === 90 || rot === 270) {
    return [sh, sw];
  }
  return [sw, sh];
}

function sampleTransformed(pattern, tx, ty, scale, rot) {
  const sw = pattern.width * scale;
  const sh = pattern.height * scale;
  const point = sourcePoint(tx, ty, sw, sh, rot);
  const sx = point[0];
  const sy = point[1];
  if (sx < 0 || sy < 0 || sx >= sw || sy >= sh) {
    return 0;
  }
  const px = Math.floor(sx / scale);
  const py = Math.floor(sy / scale);
  return pattern.cell(px, py);
}

function pixelValue(canvas, x, y) {
  if (canvas === null) {
    return { found: false, value: 0 };
  }
  if (!canvas.inside(x, y)) {
    return { found: false, value: 0 };
  }
  return { found: true, value: canvas.get(x, y) };
}

module.exports = { sourcePoint, patternExtent, sampleTransformed, pixelValue };
