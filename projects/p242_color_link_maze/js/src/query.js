"use strict";

const { cell_ok, color_ok, parse_int } = require("./parser");

function pair_text(cells) {
  let out = "";
  for (const cell of cells) {
    out += " " + cell[0] + "," + cell[1];
  }
  return out;
}

function handle_query(store, tokens) {
  if (tokens.length < 2) {
    return ["ERR", ["ERR ARGS"]];
  }
  const sub = tokens[1];
  if (sub === "BOARD") {
    if (tokens.length !== 2) {
      return ["ERR", ["ERR ARGS"]];
    }
    const lines = ["BOARD " + store.rows + " " + store.cols];
    for (let r = 1; r <= store.rows; r += 1) {
      let row = "";
      for (let c = 1; c <= store.cols; c += 1) {
        const value = store.get(r, c);
        row += value === 0 ? "." : String(value);
      }
      lines.push(row);
    }
    return ["OK", lines];
  }
  if (sub === "CELL") {
    if (tokens.length !== 4) {
      return ["ERR", ["ERR ARGS"]];
    }
    const r = parse_int(tokens[2]);
    const c = parse_int(tokens[3]);
    if (r === null || c === null) {
      return ["ERR", ["ERR ARGS"]];
    }
    if (!cell_ok(store.rows, store.cols, r, c)) {
      return ["ERR", ["ERR RANGE"]];
    }
    const value = store.get(r, c);
    const mark = value === 0 ? "." : String(value);
    return ["OK", ["CELL " + r + " " + c + " " + mark]];
  }
  if (sub === "COLOR" || sub === "ANCHORS") {
    if (tokens.length !== 3) {
      return ["ERR", ["ERR ARGS"]];
    }
    const color = parse_int(tokens[2]);
    if (color === null) {
      return ["ERR", ["ERR ARGS"]];
    }
    if (!color_ok(color)) {
      return ["ERR", ["ERR COLOR"]];
    }
    if (sub === "COLOR") {
      const cells = store.color_cells(color);
      return ["OK", ["COLOR " + color + " " + cells.length + pair_text(cells)]];
    }
    const cells = store.anchors_of(color);
    return ["OK", ["ANCHORS " + color + " " + cells.length + pair_text(cells)]];
  }
  return ["ERR", ["ERR ARGS"]];
}

module.exports = { pair_text, handle_query };
