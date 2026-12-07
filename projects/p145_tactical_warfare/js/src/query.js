"use strict";

const parser = require("./parser");

function matches(unit, side, kind, box) {
  if (side >= 0 && unit.side !== side) {
    return false;
  }
  if (kind >= 0 && unit.kind !== kind) {
    return false;
  }
  if (box !== null) {
    if (unit.x < box[0] || unit.x > box[2]) {
      return false;
    }
    if (unit.y < box[1] || unit.y > box[3]) {
      return false;
    }
  }
  return true;
}

function rangeScan(bf, args) {
  if (args.length !== 6) {
    return ["ERR ARGS"];
  }
  const side = parser.parseSide(args[0]);
  const kind = parser.parseKind(args[1]);
  if (side === null) {
    return ["ERR SIDE"];
  }
  if (kind === null) {
    return ["ERR KIND"];
  }
  const vals = [];
  for (let i = 2; i < 6; i += 1) {
    const value = parser.parseUInt(args[i]);
    if (value === null) {
      return ["ERR ARGS"];
    }
    vals.push(value);
  }
  if (vals[0] >= bf.width || vals[2] >= bf.width) {
    return ["ERR BOUNDS"];
  }
  if (vals[1] >= bf.height || vals[3] >= bf.height) {
    return ["ERR BOUNDS"];
  }
  let x0 = vals[0];
  let y0 = vals[1];
  let x1 = vals[2];
  let y1 = vals[3];
  if (x0 > x1) {
    const swapX = x0;
    x0 = x1;
    x1 = swapX;
  }
  if (y0 > y1) {
    const swapY = y0;
    y0 = y1;
    y1 = swapY;
  }
  const box = [x0, y0, x1, y1];
  const selected = [];
  for (const unit of bf.live()) {
    if (matches(unit, side, kind, box)) {
      selected.push(unit);
    }
  }
  selected.sort((a, b) => (a.uid < b.uid ? -1 : a.uid > b.uid ? 1 : 0));
  const lines = [];
  for (const unit of selected) {
    lines.push("U " + unit.uid + " " + unit.side + " " + unit.kind + " " +
      unit.x + " " + unit.y + " " + unit.hp + " " + unit.atk);
  }
  lines.push("END " + selected.length);
  return lines;
}

function countSide(bf, side) {
  let total = 0;
  for (const unit of bf.live()) {
    if (unit.side === side) {
      total += 1;
    }
  }
  return total;
}

module.exports = { matches, rangeScan, countSide };
