"use strict";

const parser = require("./parser");

function resolveRegion(canvas, args) {
  if (canvas === null || canvas === undefined) {
    return { region: null, err: "ERR NO_CANVAS" };
  }
  if (args.length < 4) {
    return { region: null, err: "ERR ARG" };
  }
  const x0 = parser.intArg(args, 0);
  const y0 = parser.intArg(args, 1);
  const x1 = parser.intArg(args, 2);
  const y1 = parser.intArg(args, 3);
  if (x0 === null || y0 === null || x1 === null || y1 === null) {
    return { region: null, err: "ERR ARG" };
  }
  if (!parser.validCoord(x0, canvas.width) || !parser.validCoord(x1, canvas.width)) {
    return { region: null, err: "ERR RANGE" };
  }
  if (!parser.validCoord(y0, canvas.height) || !parser.validCoord(y1, canvas.height)) {
    return { region: null, err: "ERR RANGE" };
  }
  if (x0 > x1 || y0 > y1) {
    return { region: null, err: "ERR RANGE" };
  }
  return { region: { x0, y0, x1, y1 }, err: null };
}

function scanRegion(canvas, region) {
  const values = [];
  for (let y = region.y0; y <= region.y1; y += 1) {
    const row = y * canvas.width;
    for (let x = region.x0; x <= region.x1; x += 1) {
      values.push(canvas.grid[row + x]);
    }
  }
  return values;
}

function rangeStat(canvas, region) {
  const values = scanRegion(canvas, region);
  if (values.length === 0) {
    return null;
  }
  let total = 0;
  let low = values[0];
  let high = values[0];
  for (let i = 0; i < values.length; i += 1) {
    const value = values[i];
    total += value;
    if (value < low) {
      low = value;
    } else if (value > high) {
      high = value;
    }
  }
  return {
    min: low, max: high, sum: total, count: values.length,
    mean: Math.floor(total / values.length),
  };
}

function filterAbove(canvas, region, threshold) {
  const values = scanRegion(canvas, region);
  let kept = 0;
  for (let i = 0; i < values.length; i += 1) {
    if (values[i] > threshold) {
      kept += 1;
    }
  }
  return kept;
}

function seamMetrics(canvas) {
  if (canvas === null || canvas === undefined) {
    return [0, 0];
  }
  let horizontal = 0;
  let vertical = 0;
  for (let row = 0; row < canvas.pixelCount(); row += canvas.width) {
    horizontal += Math.abs(canvas.grid[row] - canvas.grid[row + canvas.width - 1]);
  }
  const bottom = (canvas.height - 1) * canvas.width;
  for (let x = 0; x < canvas.width; x += 1) {
    vertical += Math.abs(canvas.grid[x] - canvas.grid[bottom + x]);
  }
  return [horizontal, vertical];
}

module.exports = { resolveRegion, scanRegion, rangeStat, filterAbove, seamMetrics };
