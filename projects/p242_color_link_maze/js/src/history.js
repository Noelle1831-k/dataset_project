"use strict";

const NODE_KIND = 0;
const LINK_KIND = 1;

function push_node(store, color, r, c) {
  store.push_history({
    kind: NODE_KIND,
    color: color,
    cells: [[r, c]],
    prev: [0],
  });
}

function push_link(store, color, cells, prev) {
  store.push_history({
    kind: LINK_KIND,
    color: color,
    cells: cells.slice(),
    prev: prev.slice(),
  });
}

function depth(store) {
  return store.history.length;
}

function undo(store) {
  const entry = store.pop_history();
  if (entry === null) {
    return null;
  }
  if (entry.kind === NODE_KIND) {
    const r = entry.cells[0][0];
    const c = entry.cells[0][1];
    store.put(r, c, 0);
    store.remove_anchor(entry.color, r, c);
    return "OK UNDO NODE " + entry.color + " " + r + " " + c;
  }
  for (let i = 0; i < entry.cells.length; i += 1) {
    store.put(entry.cells[i][0], entry.cells[i][1], entry.prev[i]);
  }
  store.clear_link(entry.color);
  return "OK UNDO LINK " + entry.color + " " + entry.cells.length;
}

module.exports = { NODE_KIND, LINK_KIND, push_node, push_link, depth, undo };
