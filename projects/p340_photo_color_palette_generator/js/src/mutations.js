"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function cmdImg(state, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const ident = parser.parseId(args[0]);
  if (ident === null) {
    return ["ERR ARG"];
  }
  const width = parser.parseIntStrict(args[1]);
  const height = parser.parseIntStrict(args[2]);
  if (width === null || height === null) {
    return ["ERR ARG"];
  }
  if (width < 1 || height < 1 || width > store.MAX_DIM || height > store.MAX_DIM) {
    return ["ERR RANGE"];
  }
  if (width * height > store.MAX_PIXELS) {
    return ["ERR RANGE"];
  }
  if (store.hasImage(state, ident)) {
    return ["ERR DUP"];
  }
  store.createImage(state, ident, width, height);
  history.record(state, "IMG", ident, [], []);
  return ["OK IMG " + ident + " " + width + " " + height];
}

function resolveTarget(state, args) {
  if (args.length !== 6) {
    return { error: "ERR SYNTAX" };
  }
  const ident = parser.parseId(args[0]);
  if (ident === null) {
    return { error: "ERR ARG" };
  }
  const image = store.findImage(state, ident);
  if (image === null) {
    return { error: "ERR ID" };
  }
  const coords = [];
  for (let pos = 1; pos <= 4; pos += 1) {
    const value = parser.parseIntStrict(args[pos]);
    if (value === null) {
      return { error: "ERR ARG" };
    }
    coords.push(value);
  }
  if (!store.validRect(image, coords[0], coords[1], coords[2], coords[3])) {
    return { error: "ERR RANGE" };
  }
  return { image, coords };
}

function cmdSet(state, args) {
  const target = resolveTarget(state, args);
  if (target.error !== undefined) {
    return [target.error];
  }
  const color = parser.parseHex(args[5]);
  if (color === null) {
    return ["ERR ARG"];
  }
  const image = target.image;
  const coords = target.coords;
  const indices = store.rectCells(image, coords[0], coords[1], coords[2], coords[3]);
  const oldValues = [];
  for (let i = 0; i < indices.length; i += 1) {
    const pos = indices[i];
    oldValues.push(image.cells[pos]);
    image.cells[pos] = color;
  }
  history.record(state, "SET", image.ident, indices, oldValues);
  return ["OK SET " + image.ident + " " + indices.length];
}

function cmdShade(state, args) {
  const target = resolveTarget(state, args);
  if (target.error !== undefined) {
    return [target.error];
  }
  const percent = parser.parseScalar(args[5], 0, 200);
  if (percent === null) {
    return ["ERR ARG"];
  }
  const image = target.image;
  const coords = target.coords;
  const indices = store.rectCells(image, coords[0], coords[1], coords[2], coords[3]);
  const oldValues = [];
  let touched = 0;
  for (let i = 0; i < indices.length; i += 1) {
    const pos = indices[i];
    const value = image.cells[pos];
    oldValues.push(value);
    if (value === store.UNSET) {
      continue;
    }
    let red = Math.floor(parser.channel(value, 16) * percent / 100);
    let green = Math.floor(parser.channel(value, 8) * percent / 100);
    let blue = Math.floor(parser.channel(value, 0) * percent / 100);
    if (red > 255) {
      red = 255;
    }
    if (green > 255) {
      green = 255;
    }
    if (blue > 255) {
      blue = 255;
    }
    image.cells[pos] = parser.packColor(red, green, blue);
    touched += 1;
  }
  if (touched > 0) {
    history.record(state, "SHADE", image.ident, indices, oldValues);
  }
  return ["OK SHADE " + image.ident + " " + touched];
}

function cmdUndo(state, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const result = history.applyUndo(state);
  if (result === null) {
    return ["ERR EMPTY"];
  }
  if (result.kind === "IMG") {
    return ["OK UNDO IMG " + result.ident];
  }
  return ["OK UNDO " + result.kind + " " + result.restored];
}

module.exports = {
  cmdImg,
  resolveTarget,
  cmdSet,
  cmdShade,
  cmdUndo,
};
