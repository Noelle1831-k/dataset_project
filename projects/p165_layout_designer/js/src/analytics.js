"use strict";

const store = require("./store");

const LAYER_SLOTS = store.LAYER_MAX + 1;

function totalArea(shapes) {
  let total = 0;
  for (const item of shapes) {
    total += store.area(item);
  }
  return total;
}

function extremum(shapes, wantMax) {
  if (shapes.length === 0) {
    return "-";
  }
  let best = shapes[0];
  for (const item of shapes) {
    const current = store.area(item);
    const reference = store.area(best);
    let better = false;
    if (wantMax) {
      better = current > reference || (current === reference && item[store.ID_FIELD] < best[store.ID_FIELD]);
    } else {
      better = current < reference || (current === reference && item[store.ID_FIELD] < best[store.ID_FIELD]);
    }
    if (better) {
      best = item;
    }
  }
  return best[store.ID_FIELD];
}

function overlapCount(shapes) {
  let count = 0;
  for (let first = 0; first < shapes.length; first += 1) {
    for (let second = first + 1; second < shapes.length; second += 1) {
      if (store.boxesOverlap(shapes[first], shapes[second])) {
        count += 1;
      }
    }
  }
  return count;
}

function layerHistogram(shapes) {
  const counts = [];
  for (let i = 0; i < LAYER_SLOTS; i += 1) {
    counts.push(0);
  }
  for (const item of shapes) {
    counts[store.layerOf(item)] += 1;
  }
  return counts.join(",");
}

function statsLine(shapes) {
  const count = shapes.length;
  const total = totalArea(shapes);
  let mean = 0;
  if (count > 0) {
    mean = Math.floor(total / count);
  }
  return "STAT n=" + count + " area=" + total + " mean=" + mean +
    " max=" + extremum(shapes, true) + " min=" + extremum(shapes, false) +
    " overlaps=" + overlapCount(shapes) + " layers=" + layerHistogram(shapes);
}

function applyStats(state, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARG"];
  }
  return [statsLine(state.shapes)];
}

module.exports = { LAYER_SLOTS, totalArea, extremum, overlapCount, layerHistogram, statsLine, applyStats };
