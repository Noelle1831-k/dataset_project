"use strict";

const analytics = require("./analytics");
const ranking = require("./ranking");
const parser = require("./parser");
const store = require("./store");

const KINDS = ["STATS", "BBOX", "HIST", "RANK"];

function bbox(canvas) {
  let minx = -1;
  let miny = -1;
  let maxx = -1;
  let maxy = -1;
  for (let y = 0; y < canvas.h; y += 1) {
    for (let x = 0; x < canvas.w; x += 1) {
      if (canvas.get(x, y) !== 1) {
        continue;
      }
      if (minx < 0 || x < minx) {
        minx = x;
      }
      if (miny < 0) {
        miny = y;
      }
      if (x > maxx) {
        maxx = x;
      }
      if (y > maxy) {
        maxy = y;
      }
    }
  }
  if (minx < 0) {
    return null;
  }
  return [minx, miny, maxx, maxy];
}

function bboxLine(canvas) {
  const box = bbox(canvas);
  if (box === null) {
    return "BBOX NONE";
  }
  const parts = ["BBOX"];
  for (const value of box) {
    parts.push(String(value));
  }
  return parts.join(" ");
}

function histLine(canvas) {
  const rows = store.rowCounts(canvas);
  const parts = ["HIST", String(rows.length)];
  for (const value of rows) {
    parts.push(String(value));
  }
  return parts.join(" ");
}

function opQuery(engine, args) {
  const canvas = engine.canvas;
  if (canvas === null) {
    return [false, "ERR NO_CANVAS"];
  }
  const kind = args[0].toUpperCase();
  if (KINDS.indexOf(kind) < 0) {
    return [false, "ERR BAD_QUERY"];
  }
  if (kind === "RANK") {
    if (args.length !== 2) {
      return [false, "ERR BAD_ARGS"];
    }
    const depth = parser.parseInteger(args[1]);
    if (depth === null) {
      return [false, "ERR BAD_ARGS"];
    }
    if (!parser.inRange(depth, 1, parser.MAX_TOP)) {
      return [false, "ERR RANGE"];
    }
    return [true, ranking.rankLine(canvas, depth)];
  }
  if (args.length !== 1) {
    return [false, "ERR BAD_ARGS"];
  }
  if (kind === "STATS") {
    return [true, analytics.statsLine(canvas)];
  }
  if (kind === "BBOX") {
    return [true, bboxLine(canvas)];
  }
  return [true, histLine(canvas)];
}

module.exports = { KINDS, bbox, bboxLine, histLine, opQuery };
