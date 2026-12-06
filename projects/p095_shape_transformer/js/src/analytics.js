"use strict";

function summarize(state) {
  const count = state.shapes.length;
  let total = 0;
  let maximum = 0;
  let minimum = 0;
  let rect = 0;
  let circle = 0;
  let tri = 0;
  let rotated = 0;
  let skewed = 0;
  for (let i = 0; i < state.shapes.length; i += 1) {
    const shape = state.shapes[i];
    const area = shape.area;
    total += area;
    if (minimum === 0 || area < minimum) {
      minimum = area;
    }
    if (area > maximum) {
      maximum = area;
    }
    if (shape.kind === "rect") {
      rect += 1;
    } else if (shape.kind === "circle") {
      circle += 1;
    } else {
      tri += 1;
    }
    if (shape.rot !== 0) {
      rotated += 1;
    }
    if (shape.skew !== 0) {
      skewed += 1;
    }
  }
  const average = count > 0 ? Math.floor(total / count) : 0;
  return {
    count,
    total,
    average,
    maximum,
    minimum,
    rect,
    circle,
    tri,
    rotated,
    skewed,
    undo: state.history.length,
  };
}

function cmdStats(state, toks) {
  if (toks.length !== 2) {
    console.log("ERR SYNTAX");
    return false;
  }
  const stats = summarize(state);
  console.log("STATS count=" + stats.count + " total_area=" + stats.total +
    " avg_area=" + stats.average + " max_area=" + stats.maximum +
    " min_area=" + stats.minimum + " rect=" + stats.rect +
    " circle=" + stats.circle + " tri=" + stats.tri +
    " rotated=" + stats.rotated + " skewed=" + stats.skewed +
    " undo=" + stats.undo);
  return true;
}

module.exports = { summarize, cmdStats };
