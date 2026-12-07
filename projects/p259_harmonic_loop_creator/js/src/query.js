"use strict";

const parser = require("./parser");

function visibleBounds(store, low, high) {
  const limit = high < store.count() ? high : store.count() - 1;
  if (low > limit) {
    return null;
  }
  return [low, limit];
}

function formatRow(store, index) {
  const step = store.steps[index];
  return [
    index,
    step.id,
    parser.noteName(step.root, store.shift),
    step.quality,
    step.beats,
    step.velocity,
  ].join(" ");
}

function listRange(store, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const low = parser.parseInteger(args[0], 0, 63);
  const high = parser.parseInteger(args[1], 0, 63);
  if (low === null || high === null || low > high) {
    return ["ERR RANGE"];
  }
  const window = visibleBounds(store, low, high);
  const rows = [];
  if (window !== null) {
    let index = window[0];
    while (index <= window[1]) {
      rows.push(formatRow(store, index));
      index += 1;
    }
  }
  return ["LIST " + rows.length].concat(rows).concat(["END"]);
}

module.exports = { visibleBounds, formatRow, listRange };
