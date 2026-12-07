"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function applyGrid(state, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const parsed = parser.parseInts(tokens.slice(1), [[0, store.GRID_MAX]]);
  if (parsed.status !== parser.OK_STATUS) {
    return [parser.intError(parsed.status)];
  }
  history.push(state, "GRID");
  state.grid = parsed.values[0];
  return ["OK GRID " + parsed.values[0]];
}

function applyDefine(state, tokens) {
  if (tokens.length !== 7) {
    return ["ERR ARG"];
  }
  if (!parser.validId(tokens[1])) {
    return ["ERR ARG"];
  }
  const spec = [[0, store.COORD_MAX], [0, store.COORD_MAX], [1, store.SIZE_MAX],
    [1, store.SIZE_MAX], [0, store.LAYER_MAX]];
  const parsed = parser.parseInts(tokens.slice(2), spec);
  if (parsed.status !== parser.OK_STATUS) {
    return [parser.intError(parsed.status)];
  }
  const shapes = state.shapes;
  if (store.findIndex(shapes, tokens[1]) >= 0) {
    return ["ERR DUPLICATE"];
  }
  if (shapes.length >= store.MAX_SHAPES) {
    return ["ERR LIMIT"];
  }
  history.push(state, "DEFINE");
  shapes.push(store.makeShape(tokens[1], parsed.values[0], parsed.values[1],
    parsed.values[2], parsed.values[3], parsed.values[4]));
  return ["OK DEFINE " + tokens[1]];
}

function applyMove(state, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARG"];
  }
  if (!parser.validId(tokens[1])) {
    return ["ERR ARG"];
  }
  const parsed = parser.parseInts(tokens.slice(2), [[0, store.COORD_MAX], [0, store.COORD_MAX]]);
  if (parsed.status !== parser.OK_STATUS) {
    return [parser.intError(parsed.status)];
  }
  const index = store.findIndex(state.shapes, tokens[1]);
  if (index < 0) {
    return ["ERR NOT_FOUND"];
  }
  history.push(state, "MOVE");
  const item = state.shapes[index];
  item[store.X_FIELD] = parsed.values[0];
  item[store.Y_FIELD] = parsed.values[1];
  return ["OK MOVE " + tokens[1]];
}

function applyResize(state, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARG"];
  }
  if (!parser.validId(tokens[1])) {
    return ["ERR ARG"];
  }
  const parsed = parser.parseInts(tokens.slice(2), [[1, store.SIZE_MAX], [1, store.SIZE_MAX]]);
  if (parsed.status !== parser.OK_STATUS) {
    return [parser.intError(parsed.status)];
  }
  const index = store.findIndex(state.shapes, tokens[1]);
  if (index < 0) {
    return ["ERR NOT_FOUND"];
  }
  history.push(state, "RESIZE");
  const item = state.shapes[index];
  item[store.W_FIELD] = parsed.values[0];
  item[store.H_FIELD] = parsed.values[1];
  return ["OK RESIZE " + tokens[1]];
}

function applyAlign(state, tokens) {
  if (tokens.length < 4) {
    return ["ERR ARG"];
  }
  const axis = tokens[1].toUpperCase();
  if (axis !== "X" && axis !== "Y") {
    return ["ERR ARG"];
  }
  if (!parser.validId(tokens[2])) {
    return ["ERR ARG"];
  }
  const ids = tokens.slice(3);
  for (const target of ids) {
    if (!parser.validId(target)) {
      return ["ERR ARG"];
    }
  }
  const shapes = state.shapes;
  const anchor = store.findIndex(shapes, tokens[2]);
  if (anchor < 0) {
    return ["ERR NOT_FOUND"];
  }
  const targets = [];
  for (const target of ids) {
    const index = store.findIndex(shapes, target);
    if (index < 0) {
      return ["ERR NOT_FOUND"];
    }
    targets.push(index);
  }
  history.push(state, "ALIGN");
  const base = shapes[anchor];
  for (const index of targets) {
    if (axis === "X") {
      shapes[index][store.X_FIELD] = base[store.X_FIELD];
    } else {
      shapes[index][store.Y_FIELD] = base[store.Y_FIELD];
    }
  }
  return ["OK ALIGN " + targets.length];
}

module.exports = {
  applyGrid,
  applyDefine,
  applyMove,
  applyResize,
  applyAlign,
};
