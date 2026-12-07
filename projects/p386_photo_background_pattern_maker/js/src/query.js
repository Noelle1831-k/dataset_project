"use strict";

function elemsForLayer(app, lid) {
  const picked = [];
  for (const elem of app.elems) {
    if (elem.layer === lid) {
      picked.push(elem);
    }
  }
  return picked;
}

function fitsCanvas(app, x, y, w, h) {
  if (x < 0 || y < 0 || w < 1 || h < 1) {
    return false;
  }
  return x + w <= app.w && y + h <= app.h;
}

function maxElemWidth(app) {
  let best = 0;
  for (const elem of app.elems) {
    if (elem.w > best) {
      best = elem.w;
    }
  }
  return best;
}

function styleCount(app) {
  const seen = new Set();
  for (const layer of app.layers) {
    seen.add(layer.style);
  }
  return seen.size;
}

function patternAxis(extent, size, gap) {
  const period = size + gap;
  const full = Math.floor(extent / period);
  const rem = extent % period;
  let covered = full * size;
  if (rem < size) {
    covered += rem;
  } else {
    covered += size;
  }
  return covered;
}

function patternArea(layer, width, height) {
  if (width <= 0 || height <= 0) {
    return 0;
  }
  return patternAxis(width, layer.size, layer.repeat) * patternAxis(height, layer.size, layer.repeat);
}

function unionArea(rects) {
  if (rects.length === 0) {
    return 0;
  }
  const xs = [];
  for (const rect of rects) {
    xs.push(rect.x);
    xs.push(rect.x + rect.w);
  }
  xs.sort((a, b) => a - b);
  let totalArea = 0;
  for (let i = 0; i < xs.length - 1; i += 1) {
    const x0 = xs[i];
    const x1 = xs[i + 1];
    if (x1 <= x0) {
      continue;
    }
    const spans = [];
    for (const rect of rects) {
      if (rect.x <= x0 && rect.x + rect.w >= x1) {
        spans.push([rect.y, rect.y + rect.h]);
      }
    }
    if (spans.length === 0) {
      continue;
    }
    spans.sort((a, b) => a[0] - b[0] || a[1] - b[1]);
    let merged = 0;
    let cur0 = spans[0][0];
    let cur1 = spans[0][1];
    for (let j = 1; j < spans.length; j += 1) {
      const lo = spans[j][0];
      const hi = spans[j][1];
      if (lo > cur1) {
        merged += cur1 - cur0;
        cur0 = lo;
        cur1 = hi;
      } else if (hi > cur1) {
        cur1 = hi;
      }
    }
    merged += cur1 - cur0;
    totalArea += (x1 - x0) * merged;
  }
  return totalArea;
}

module.exports = { elemsForLayer, fitsCanvas, maxElemWidth, styleCount, patternAxis, patternArea, unionArea };
