"use strict";

const query = require("./query");
const store = require("./store");

function compute(items) {
  let count = 0;
  let total = 0;
  let minimum = 0;
  let maximum = 0;
  let bx0 = 0;
  let by0 = 0;
  let bx1 = 0;
  let by1 = 0;
  for (const shape of items) {
    const area = store.shapeArea(shape);
    if (count === 0) {
      minimum = area;
      maximum = area;
      bx0 = shape.x;
      by0 = shape.y;
      bx1 = shape.x + shape.w;
      by1 = shape.y + shape.h;
    } else {
      if (area < minimum) {
        minimum = area;
      }
      if (area > maximum) {
        maximum = area;
      }
      if (shape.x < bx0) {
        bx0 = shape.x;
      }
      if (shape.y < by0) {
        by0 = shape.y;
      }
      const right = shape.x + shape.w;
      const bottom = shape.y + shape.h;
      if (right > bx1) {
        bx1 = right;
      }
      if (bottom > by1) {
        by1 = bottom;
      }
    }
    total += area;
    count += 1;
  }
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, min: 0, max: 0, bx0: 0, by0: 0, bx1: 0, by1: 0 };
  }
  return {
    count: count,
    total: total,
    mean: Math.floor(total / count),
    min: minimum,
    max: maximum,
    bx0: bx0,
    by0: by0,
    bx1: bx1,
    by1: by1,
  };
}

function cmdStats(state, tokens) {
  if (tokens.length > 1) {
    return "ERR SYNTAX";
  }
  const [group, error] = query.parseGroup(tokens);
  if (error !== null) {
    return "ERR " + error;
  }
  const items = query.select(state, group);
  const stats = compute(items);
  return [
    "STATS",
    group,
    stats.count,
    stats.total,
    stats.mean,
    stats.min,
    stats.max,
    stats.bx0,
    stats.by0,
    stats.bx1,
    stats.by1,
  ].join(" ");
}

module.exports = { compute, cmdStats };
