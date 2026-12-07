"use strict";

const parser = require("./parser");
const store = require("./store");

function selectIds(shapes, x, y, w, h) {
  const ids = [];
  for (const item of shapes) {
    if (store.bboxContains(item, x, y, w, h)) {
      ids.push(item[store.ID_FIELD]);
    }
  }
  ids.sort();
  return ids;
}

function formatSelect(ids) {
  if (ids.length === 0) {
    return "SEL 0 -";
  }
  return "SEL " + ids.length + " " + ids.join(",");
}

function applySelect(state, tokens) {
  if (tokens.length !== 5) {
    return ["ERR ARG"];
  }
  const spec = [[0, store.COORD_MAX], [0, store.COORD_MAX], [1, store.SIZE_MAX], [1, store.SIZE_MAX]];
  const parsed = parser.parseInts(tokens.slice(1), spec);
  if (parsed.status !== parser.OK_STATUS) {
    return [parser.intError(parsed.status)];
  }
  const ids = selectIds(state.shapes, parsed.values[0], parsed.values[1],
    parsed.values[2], parsed.values[3]);
  return [formatSelect(ids)];
}

function orderedById(shapes) {
  const ordered = [];
  for (const item of shapes) {
    ordered.push(item);
  }
  let index = 1;
  while (index < ordered.length) {
    let cursor = index;
    const held = ordered[cursor];
    while (cursor > 0 && ordered[cursor - 1][store.ID_FIELD] > held[store.ID_FIELD]) {
      ordered[cursor] = ordered[cursor - 1];
      cursor -= 1;
    }
    ordered[cursor] = held;
    index += 1;
  }
  return ordered;
}

function formatShape(item) {
  return "SHAPE " + item[store.ID_FIELD] + " " + item[store.X_FIELD] + " " +
    item[store.Y_FIELD] + " " + item[store.W_FIELD] + " " + item[store.H_FIELD] +
    " " + item[store.L_FIELD];
}

function applyExport(state, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARG"];
  }
  const lines = ["EXPORT " + state.shapes.length];
  for (const item of orderedById(state.shapes)) {
    lines.push(formatShape(item));
  }
  return lines;
}

module.exports = { selectIds, formatSelect, applySelect, orderedById, formatShape, applyExport };
