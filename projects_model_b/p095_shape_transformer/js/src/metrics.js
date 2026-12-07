"use strict";

const { RECT, CIRCLE, POLYGON, shapeArea, shapeStatus } = require("./domain");

function median(values) {
  const ordered = values.slice().sort((a, b) => a - b);
  const count = ordered.length;
  if (count % 2 === 1) {
    return ordered[(count - 1) / 2];
  }
  return Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
}

function summarize(shapes) {
  const values = shapes.map((shape) => shapeArea(shape));
  const count = values.length;
  let total = 0;
  for (const value of values) {
    total += value;
  }
  let mean = 0;
  let middle = 0;
  let minimum = 0;
  let maximum = 0;
  if (count > 0) {
    mean = Math.floor(total / count);
    middle = median(values);
    minimum = Math.min(...values);
    maximum = Math.max(...values);
  }
  const counts = { [RECT]: 0, [CIRCLE]: 0, [POLYGON]: 0 };
  let alerts = 0;
  for (const shape of shapes) {
    counts[shape.kind] += 1;
    if (shapeStatus(shape) !== "normal") {
      alerts += 1;
    }
  }
  return { count, total, mean, middle, minimum, maximum,
    rect: counts[RECT], circle: counts[CIRCLE], polygon: counts[POLYGON], alerts };
}

function formatReport(summary, version) {
  return "REPORT count=" + summary.count + " sum=" + summary.total +
    " mean=" + summary.mean + " median=" + summary.middle +
    " min=" + summary.minimum + " max=" + summary.maximum +
    " rect=" + summary.rect + " circle=" + summary.circle +
    " polygon=" + summary.polygon + " alerts=" + summary.alerts +
    " version=" + version;
}

function formatShape(shape) {
  return "SHAPE id=" + shape.ident + " type=" + shape.kind +
    " x=" + shape.x + " y=" + shape.y + " w=" + shape.w + " h=" + shape.h +
    " r=" + shape.r + " sides=" + shape.sides + " scale=" + shape.scale +
    " rot=" + shape.rot + " skew=" + shape.skew +
    " distort=" + shape.distort + " area=" + shapeArea(shape) +
    " status=" + shapeStatus(shape);
}

function formatMatch(shape) {
  return "MATCH id=" + shape.ident + " type=" + shape.kind +
    " area=" + shapeArea(shape);
}

function formatTop(rank, shape) {
  return "TOP rank=" + rank + " id=" + shape.ident + " area=" + shapeArea(shape);
}

module.exports = {
  median, summarize, formatReport, formatShape, formatMatch, formatTop,
};
