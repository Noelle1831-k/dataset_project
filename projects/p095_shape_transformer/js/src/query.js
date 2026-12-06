"use strict";

const parser = require("./parser");
const store = require("./store");

function compareId(a, b) {
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function byId(state) {
  const rows = state.shapes.slice();
  rows.sort(compareId);
  return rows;
}

function printShape(shape) {
  console.log("SHAPE " + shape.id + " " + shape.kind + " " + shape.x + " " + shape.y +
    " " + shape.w + " " + shape.h + " " + shape.rot + " " + shape.skew + " " + shape.area);
}

function cmdList(state, toks) {
  if (toks.length !== 2 && toks.length !== 3) {
    console.log("ERR SYNTAX");
    return false;
  }
  let kind = null;
  if (toks.length === 3) {
    kind = toks[2];
    if (!parser.validKind(kind)) {
      console.log("ERR ARG");
      return false;
    }
  }
  let rows = byId(state);
  if (kind !== null) {
    rows = rows.filter((shape) => shape.kind === kind);
  }
  console.log("OK LIST " + rows.length);
  for (let i = 0; i < rows.length; i += 1) {
    printShape(rows[i]);
  }
  return true;
}

function cmdFind(state, toks) {
  if (toks.length !== 3) {
    console.log("ERR SYNTAX");
    return false;
  }
  const shapeId = toks[2];
  if (!parser.validId(shapeId)) {
    console.log("ERR ARG");
    return false;
  }
  const index = store.findIndex(state, shapeId);
  if (index < 0) {
    console.log("ERR NOENT");
    return false;
  }
  console.log("OK FIND 1");
  printShape(state.shapes[index]);
  return true;
}

function cmdIntersect(state, toks) {
  if (toks.length !== 6 && toks.length !== 7) {
    console.log("ERR SYNTAX");
    return false;
  }
  const x1 = parser.parseInteger(toks[2]);
  const y1 = parser.parseInteger(toks[3]);
  const x2 = parser.parseInteger(toks[4]);
  const y2 = parser.parseInteger(toks[5]);
  if (!parser.inRange(x1, 0, 100000) || !parser.inRange(y1, 0, 100000)) {
    console.log("ERR ARG");
    return false;
  }
  if (!parser.inRange(x2, 0, 100000) || !parser.inRange(y2, 0, 100000)) {
    console.log("ERR ARG");
    return false;
  }
  if (x1 > x2 || y1 > y2) {
    console.log("ERR ARG");
    return false;
  }
  let kind = null;
  if (toks.length === 7) {
    kind = toks[6];
    if (!parser.validKind(kind)) {
      console.log("ERR ARG");
      return false;
    }
  }
  const rows = [];
  const ordered = byId(state);
  for (let i = 0; i < ordered.length; i += 1) {
    const shape = ordered[i];
    if (kind !== null && shape.kind !== kind) {
      continue;
    }
    if (shape.x <= x2 && shape.x + shape.w >= x1) {
      if (shape.y <= y2 && shape.y + shape.h >= y1) {
        rows.push(shape);
      }
    }
  }
  console.log("OK INTERSECT " + rows.length);
  for (let i = 0; i < rows.length; i += 1) {
    printShape(rows[i]);
  }
  return true;
}

function dispatchQuery(state, toks) {
  if (toks.length < 2) {
    console.log("ERR SYNTAX");
    return false;
  }
  if (toks[1] === "LIST") {
    return cmdList(state, toks);
  }
  if (toks[1] === "FIND") {
    return cmdFind(state, toks);
  }
  if (toks[1] === "INTERSECT") {
    return cmdIntersect(state, toks);
  }
  console.log("ERR SYNTAX");
  return false;
}

module.exports = { byId, printShape, cmdList, cmdFind, cmdIntersect, dispatchQuery };
