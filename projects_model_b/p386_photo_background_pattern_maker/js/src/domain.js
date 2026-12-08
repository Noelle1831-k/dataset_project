"use strict";

const { STYLE_BONUS } = require("./lexer");

function colorLuma(color) {
  const red = parseInt(color.slice(0, 2), 16);
  const green = parseInt(color.slice(2, 4), 16);
  const blue = parseInt(color.slice(4, 6), 16);
  return Math.floor((red * 3 + green * 6 + blue * 10) / 10);
}

function createCanvas(ident, width, height, tone) {
  if (width < 1 || height < 1 || tone < 0 || tone > 255) {
    throw new Error("canvas invariant");
  }
  return {
    id: ident,
    width,
    height,
    tone,
    pattern: null,
    shapes: [],
  };
}

function createPattern(style, scale, opacity, color) {
  return { style, scale, opacity, color };
}

function createShape(kind, x, y, size) {
  return { kind, x, y, size };
}

function hasPattern(canvas) {
  return canvas.pattern !== null;
}

function shapeCount(canvas) {
  return canvas.shapes.length;
}

function canvasScore(canvas) {
  if (canvas.pattern === null) {
    return 0;
  }
  const p = canvas.pattern;
  let total = canvas.tone * 2 + colorLuma(p.color) * 2;
  total += p.opacity * 5 + p.scale * 4;
  total += STYLE_BONUS[p.style] * 3 + canvas.shapes.length * 7;
  return Math.floor(total / 2);
}

function patternName(canvas) {
  return hasPattern(canvas) ? canvas.pattern.style : "none";
}

module.exports = {
  colorLuma,
  createCanvas,
  createPattern,
  createShape,
  hasPattern,
  shapeCount,
  canvasScore,
  patternName,
};
