"use strict";

const { MAX_PATH, cell_ok, color_ok } = require("./parser");
const history = require("./history");

function duplicate_cell(coords) {
  const seen = [];
  for (const cell of coords) {
    if (seen.some((other) => other[0] === cell[0] && other[1] === cell[1])) {
      return true;
    }
    seen.push(cell);
  }
  return false;
}

function gap_cell(coords) {
  for (let i = 1; i < coords.length; i += 1) {
    let dr = coords[i - 1][0] - coords[i][0];
    if (dr < 0) {
      dr = -dr;
    }
    let dc = coords[i - 1][1] - coords[i][1];
    if (dc < 0) {
      dc = -dc;
    }
    if (dr + dc !== 1) {
      return true;
    }
  }
  return false;
}

function same_cell(a, b) {
  return a[0] === b[0] && a[1] === b[1];
}

function apply_node(store, color, r, c) {
  if (!color_ok(color)) {
    return ["ERR", ["ERR COLOR"]];
  }
  if (!cell_ok(store.rows, store.cols, r, c)) {
    return ["ERR", ["ERR RANGE"]];
  }
  if (store.get(r, c) !== 0) {
    return ["ERR", ["ERR OCCUPIED"]];
  }
  if (store.anchor_count(color) >= 2) {
    return ["ERR", ["ERR LIMIT"]];
  }
  if (!store.add_anchor(color, r, c)) {
    return ["ERR", ["ERR LIMIT"]];
  }
  store.put(r, c, color);
  history.push_node(store, color, r, c);
  const count = store.anchor_count(color);
  const line = "OK NODE " + color + " " + r + " " + c + " " + count;
  return ["OK", [line]];
}

function apply_link(store, color, coords) {
  if (!color_ok(color)) {
    return ["ERR", ["ERR COLOR"]];
  }
  const count = coords.length;
  if (count < 2 || count > MAX_PATH) {
    return ["ERR", ["ERR RANGE"]];
  }
  for (const cell of coords) {
    if (!cell_ok(store.rows, store.cols, cell[0], cell[1])) {
      return ["ERR", ["ERR RANGE"]];
    }
  }
  if (store.anchor_count(color) !== 2) {
    return ["ERR", ["ERR ANCHOR"]];
  }
  if (store.has_link(color)) {
    return ["ERR", ["ERR EXISTS"]];
  }
  if (duplicate_cell(coords)) {
    return ["ERR", ["ERR DUPCOORD"]];
  }
  if (gap_cell(coords)) {
    return ["ERR", ["ERR GAP"]];
  }
  const ends = store.anchors_of(color);
  const head = coords[0];
  const tail = coords[count - 1];
  const forward = same_cell(head, ends[0]) && same_cell(tail, ends[1]);
  const backward = same_cell(head, ends[1]) && same_cell(tail, ends[0]);
  if (!forward && !backward) {
    return ["ERR", ["ERR ENDPOINT"]];
  }
  for (const cell of coords) {
    const current = store.get(cell[0], cell[1]);
    if (current !== 0 && current !== color) {
      return ["ERR", ["ERR BLOCKED"]];
    }
  }
  const prev = [];
  for (const cell of coords) {
    prev.push(store.get(cell[0], cell[1]));
  }
  for (const cell of coords) {
    store.put(cell[0], cell[1], color);
  }
  store.set_link(color, coords);
  history.push_link(store, color, coords, prev);
  const added = 100 + 10 * (count - 2);
  return ["OK", ["OK LINK " + color + " " + count + " " + added]];
}

module.exports = { duplicate_cell, gap_cell, same_cell, apply_node, apply_link };
