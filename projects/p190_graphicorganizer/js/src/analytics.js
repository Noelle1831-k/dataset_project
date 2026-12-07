"use strict";

function computeStats(store) {
  const items = Array.from(store.items.values());
  if (items.length === 0) {
    return { count: 0, total: 0, mean: 0, minx: 0, miny: 0,
      maxx: 0, maxy: 0, layers: [] };
  }
  let total = 0;
  let minx = items[0].x;
  let miny = items[0].y;
  let maxx = items[0].x + items[0].w;
  let maxy = items[0].y + items[0].h;
  for (const item of items) {
    total += item.w * item.h;
    if (item.x < minx) {
      minx = item.x;
    }
    if (item.y < miny) {
      miny = item.y;
    }
    const right = item.x + item.w;
    const bottom = item.y + item.h;
    if (right > maxx) {
      maxx = right;
    }
    if (bottom > maxy) {
      maxy = bottom;
    }
  }
  return { count: items.length, total, mean: Math.floor(total / items.length),
    minx, miny, maxx, maxy, layers: store.layers() };
}

function intersectionArea(first, second) {
  const left = Math.max(first.x, second.x);
  const right = Math.min(first.x + first.w, second.x + second.w);
  const top = Math.max(first.y, second.y);
  const bottom = Math.min(first.y + first.h, second.y + second.h);
  const width = right - left;
  const height = bottom - top;
  if (width <= 0 || height <= 0) {
    return 0;
  }
  return width * height;
}

function pairBefore(first, second) {
  if (first[0] !== second[0]) {
    return first[0] < second[0];
  }
  return first[1] < second[1];
}

function computeOverlap(store) {
  const items = store.ordered();
  let pairs = 0;
  let total = 0;
  let maximum = 0;
  let best = null;
  for (let i = 0; i < items.length; i += 1) {
    for (let j = i + 1; j < items.length; j += 1) {
      const area = intersectionArea(items[i], items[j]);
      if (area <= 0) {
        continue;
      }
      pairs += 1;
      total += area;
      const key = items[i].id < items[j].id
        ? [items[i].id, items[j].id] : [items[j].id, items[i].id];
      if (area > maximum || (area === maximum &&
          (best === null || pairBefore(key, best.key)))) {
        maximum = area;
        best = { key, area };
      }
    }
  }
  return { pairs, total, max: maximum,
    best: best === null ? null : [best.key[0], best.key[1], best.area] };
}

module.exports = { computeStats, intersectionArea, pairBefore, computeOverlap };
