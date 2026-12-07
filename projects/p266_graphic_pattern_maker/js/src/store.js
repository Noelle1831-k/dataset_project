"use strict";

const rules = require("./parser");

class Canvas {
  constructor(width, height) {
    this.width = width;
    this.height = height;
    this.cells = [];
    for (let i = 0; i < width * height; i += 1) {
      this.cells.push(0);
    }
  }

  index(x, y) {
    return y * this.width + x;
  }

  inside(x, y) {
    return x >= 0 && x < this.width && y >= 0 && y < this.height;
  }

  get(x, y) {
    return this.cells[this.index(x, y)];
  }

  put(x, y, value) {
    this.cells[this.index(x, y)] = value;
  }

  cloneCells() {
    return this.cells.slice();
  }

  fillFrom(other) {
    if (other.length !== this.cells.length) {
      return false;
    }
    for (let i = 0; i < this.cells.length; i += 1) {
      this.cells[i] = other[i];
    }
    return true;
  }

  area() {
    return this.width * this.height;
  }
}

class Pattern {
  constructor(name, width, height, cells) {
    this.name = name;
    this.width = width;
    this.height = height;
    this.cells = cells;
  }

  cell(px, py) {
    return this.cells[py * this.width + px];
  }
}

class PatternLibrary {
  constructor() {
    this.patterns = new Map();
  }

  add(pattern) {
    if (this.patterns.has(pattern.name)) {
      return false;
    }
    this.patterns.set(pattern.name, pattern);
    return true;
  }

  find(name) {
    if (!this.patterns.has(name)) {
      return null;
    }
    return this.patterns.get(name);
  }

  count() {
    return this.patterns.size;
  }
}

function makeCanvas(width, height) {
  if (!rules.validDims(width, height)) {
    return null;
  }
  return new Canvas(width, height);
}

function makePattern(name, width, height, cells) {
  if (!rules.validPatternDims(width, height)) {
    return null;
  }
  if (cells === null || cells.length !== width * height) {
    return null;
  }
  if (name.length === 0 || name.length > 16) {
    return null;
  }
  return new Pattern(name, width, height, cells.slice());
}

module.exports = { Canvas, Pattern, PatternLibrary, makeCanvas, makePattern };
