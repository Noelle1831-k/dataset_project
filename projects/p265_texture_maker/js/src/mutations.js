"use strict";

const parser = require("./parser");
const query = require("./query");
const { Canvas, clamp, mixHash } = require("./store");

const BLEND_MODES = ["SET", "ADD", "MUL", "SUB"];

function doNew(canvas, args, history) {
  const width = parser.intArg(args, 0);
  const height = parser.intArg(args, 1);
  const base = parser.intArg(args, 2);
  if (width === null || height === null || base === null) {
    return { canvas: canvas, reply: "ERR ARG" };
  }
  if (!parser.validDim(width) || !parser.validDim(height)) {
    return { canvas: canvas, reply: "ERR RANGE" };
  }
  if (!parser.validValue(base)) {
    return { canvas: canvas, reply: "ERR RANGE" };
  }
  history.clear();
  return { canvas: new Canvas(width, height, base), reply: "OK NEW " + width + " " + height };
}

function doSet(canvas, history, args) {
  if (canvas === null || canvas === undefined) {
    return "ERR NO_CANVAS";
  }
  if (args.length < 3) {
    return "ERR ARG";
  }
  const x = parser.intArg(args, 0);
  const y = parser.intArg(args, 1);
  const value = parser.intArg(args, 2);
  if (x === null || y === null || value === null) {
    return "ERR ARG";
  }
  if (!parser.validCoord(x, canvas.width) || !parser.validCoord(y, canvas.height)) {
    return "ERR RANGE";
  }
  if (!parser.validValue(value)) {
    return "ERR RANGE";
  }
  history.push(canvas);
  canvas.put(x, y, value);
  return "OK SET " + x + " " + y;
}

function doRect(canvas, history, args) {
  const resolved = query.resolveRegion(canvas, args);
  if (resolved.err !== null) {
    return resolved.err;
  }
  const value = parser.intArg(args, 4);
  if (value === null) {
    return "ERR ARG";
  }
  if (!parser.validValue(value)) {
    return "ERR RANGE";
  }
  const region = resolved.region;
  history.push(canvas);
  let painted = 0;
  for (let y = region.y0; y <= region.y1; y += 1) {
    const row = y * canvas.width;
    for (let x = region.x0; x <= region.x1; x += 1) {
      canvas.grid[row + x] = value;
      painted += 1;
    }
  }
  return "OK RECT " + painted;
}

function doNoise(canvas, history, args) {
  if (canvas === null || canvas === undefined) {
    return "ERR NO_CANVAS";
  }
  if (args.length < 3) {
    return "ERR ARG";
  }
  const seed = parser.intArg(args, 0);
  const amplitude = parser.intArg(args, 1);
  const cell = parser.intArg(args, 2);
  if (seed === null || amplitude === null || cell === null) {
    return "ERR ARG";
  }
  if (!parser.inRange(seed, 0, 1000000000) || !parser.validValue(amplitude)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(cell, 1, 32)) {
    return "ERR RANGE";
  }
  history.push(canvas);
  const span = 2 * amplitude + 1;
  let painted = 0;
  for (let y = 0; y < canvas.height; y += 1) {
    const row = y * canvas.width;
    for (let x = 0; x < canvas.width; x += 1) {
      const offset = mixHash(seed, x, y, cell) % span - amplitude;
      canvas.grid[row + x] = clamp(canvas.grid[row + x] + offset);
      painted += 1;
    }
  }
  return "OK NOISE " + painted;
}

function blendTarget(mode, current, value) {
  if (mode === "SET") {
    return value;
  }
  if (mode === "ADD") {
    return clamp(current + value);
  }
  if (mode === "MUL") {
    return clamp(Math.floor((current * value) / 255));
  }
  return clamp(current - value);
}

function doBlend(canvas, history, args) {
  if (canvas === null || canvas === undefined) {
    return "ERR NO_CANVAS";
  }
  if (args.length < 7) {
    return "ERR ARG";
  }
  const mode = args[0].toUpperCase();
  if (BLEND_MODES.indexOf(mode) < 0) {
    return "ERR MODE";
  }
  const resolved = query.resolveRegion(canvas, args.slice(1));
  if (resolved.err !== null) {
    return resolved.err;
  }
  const value = parser.intArg(args, 5);
  const alpha = parser.intArg(args, 6);
  if (value === null || alpha === null) {
    return "ERR ARG";
  }
  if (!parser.validValue(value) || !parser.inRange(alpha, 0, 10000)) {
    return "ERR RANGE";
  }
  const region = resolved.region;
  history.push(canvas);
  let painted = 0;
  for (let y = region.y0; y <= region.y1; y += 1) {
    const row = y * canvas.width;
    for (let x = region.x0; x <= region.x1; x += 1) {
      const current = canvas.grid[row + x];
      const target = blendTarget(mode, current, value);
      canvas.grid[row + x] = Math.floor((current * (10000 - alpha) + target * alpha) / 10000);
      painted += 1;
    }
  }
  return "OK BLEND " + painted;
}

module.exports = { BLEND_MODES, doNew, doSet, doRect, doNoise, blendTarget, doBlend };
