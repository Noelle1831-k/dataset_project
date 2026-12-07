"use strict";

const parser = require("./parser");

class Canvas {
  constructor(width, height, fill) {
    this.w = width;
    this.h = height;
    this.cells = new Array(width * height).fill(fill);
  }

  index(x, y) {
    return y * this.w + x;
  }

  get(x, y) {
    return this.cells[y * this.w + x];
  }

  put(x, y, value) {
    this.cells[y * this.w + x] = value;
  }

  inside(x, y) {
    if (x < 0 || y < 0) {
      return false;
    }
    if (x >= this.w || y >= this.h) {
      return false;
    }
    return true;
  }

  clone() {
    const copy = new Canvas(this.w, this.h, 0);
    copy.cells = this.cells.slice();
    return copy;
  }

  area() {
    return this.w * this.h;
  }
}

class Engine {
  constructor() {
    this.canvas = null;
  }

  ready() {
    return this.canvas !== null;
  }
}

function makeCanvas(width, height, fill) {
  if (!parser.capacityOk(width, height)) {
    return null;
  }
  return new Canvas(width, height, fill);
}

function snapshot(canvas) {
  if (canvas === null) {
    return null;
  }
  return { w: canvas.w, h: canvas.h, cells: canvas.cells.slice() };
}

function restore(snap) {
  if (snap === null) {
    return null;
  }
  const canvas = new Canvas(snap.w, snap.h, 0);
  canvas.cells = snap.cells.slice();
  return canvas;
}

function rowCounts(canvas) {
  const rows = [];
  for (let y = 0; y < canvas.h; y += 1) {
    let total = 0;
    const base = y * canvas.w;
    for (let x = 0; x < canvas.w; x += 1) {
      if (canvas.cells[base + x] === 1) {
        total += 1;
      }
    }
    rows.push(total);
  }
  return rows;
}

function countValue(canvas, value) {
  let total = 0;
  for (let i = 0; i < canvas.cells.length; i += 1) {
    if (canvas.cells[i] === value) {
      total += 1;
    }
  }
  return total;
}

function dimsText(canvas) {
  return String(canvas.w) + " " + String(canvas.h);
}

module.exports = {
  Canvas,
  Engine,
  makeCanvas,
  snapshot,
  restore,
  rowCounts,
  countValue,
  dimsText,
};
