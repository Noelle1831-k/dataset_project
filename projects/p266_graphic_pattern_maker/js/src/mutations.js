"use strict";

const rules = require("./parser");
const view = require("./query");

function blend(old, color, opacity) {
  const keep = 100 - opacity;
  return Math.floor((old * keep + color * opacity) / 100);
}

function applyPattern(canvas, library, history, name, x, y, scale, rot, opacity) {
  if (canvas === null) {
    return "NOINIT";
  }
  const pattern = library.find(name);
  if (pattern === null) {
    return "NOPATTERN";
  }
  if (!rules.inRange(scale, 1, 4)) {
    return "VALUE";
  }
  if (!rules.validRotation(rot)) {
    return "VALUE";
  }
  if (!rules.inRange(opacity, 0, 100)) {
    return "VALUE";
  }
  if (!canvas.inside(x, y)) {
    return "BOUNDS";
  }
  const extent = view.patternExtent(pattern, scale, rot);
  const bw = extent[0];
  const bh = extent[1];
  history.push(canvas.cloneCells());
  for (let ty = 0; ty < bh; ty += 1) {
    for (let tx = 0; tx < bw; tx += 1) {
      const color = view.sampleTransformed(pattern, tx, ty, scale, rot);
      if (color === 0) {
        continue;
      }
      const gx = x + tx;
      const gy = y + ty;
      if (!canvas.inside(gx, gy)) {
        continue;
      }
      canvas.put(gx, gy, blend(canvas.get(gx, gy), color, opacity));
    }
  }
  return null;
}

function fillRect(canvas, history, x0, y0, x1, y1, color) {
  if (canvas === null) {
    return "NOINIT";
  }
  if (!rules.validColor(color)) {
    return "VALUE";
  }
  if (!canvas.inside(x0, y0)) {
    return "BOUNDS";
  }
  if (!canvas.inside(x1, y1)) {
    return "BOUNDS";
  }
  if (x0 > x1 || y0 > y1) {
    return "BOUNDS";
  }
  history.push(canvas.cloneCells());
  for (let y = y0; y <= y1; y += 1) {
    for (let x = x0; x <= x1; x += 1) {
      canvas.put(x, y, color);
    }
  }
  return null;
}

module.exports = { blend, applyPattern, fillRect };
