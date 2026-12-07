"use strict";

const store = require("./store");

function push(app, entry) {
  if (app.history.length >= store.MAX_HISTORY) {
    app.history.shift();
  }
  app.history.push(entry);
}

function recordLayerAdd(app, layer) {
  push(app, { kind: "layer", id: layer.id });
}

function recordElemAdd(app, elem) {
  push(app, { kind: "elem", id: elem.id });
}

function recordMove(app, elem, ox, oy) {
  push(app, { kind: "move", id: elem.id, x: ox, y: oy });
}

function recordElemDel(app, elem, pos) {
  push(app, { kind: "del_elem", elem, pos });
}

function recordLayerDel(app, layer, pos, elems, positions) {
  push(app, { kind: "del_layer", layer, pos, elems, positions });
}

function undo(app) {
  if (app.history.length === 0) {
    return null;
  }
  const entry = app.history.pop();
  const kind = entry.kind;
  if (kind === "layer") {
    app.removeLayer(entry.id);
    return `LAYER ${entry.id}`;
  }
  if (kind === "elem") {
    app.removeElem(entry.id);
    return `ELEM ${entry.id}`;
  }
  if (kind === "move") {
    const idx = app.findElem(entry.id);
    if (idx >= 0) {
      app.elems[idx].x = entry.x;
      app.elems[idx].y = entry.y;
    }
    return `MOVE ${entry.id}`;
  }
  if (kind === "del_elem") {
    app.insertElem(entry.pos, entry.elem);
    return `DEL ELEM ${entry.elem.id}`;
  }
  if (kind === "del_layer") {
    for (let k = 0; k < entry.elems.length; k += 1) {
      app.insertElem(entry.positions[k], entry.elems[k]);
    }
    app.insertLayer(entry.pos, entry.layer);
    return `DEL LAYER ${entry.layer.id}`;
  }
  return null;
}

function handleUndo(app, toks) {
  if (toks.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const label = undo(app);
  if (label === null) {
    return ["ERR EMPTY"];
  }
  return [`OK UNDO ${label}`];
}

module.exports = { push, recordLayerAdd, recordElemAdd, recordMove, recordElemDel, recordLayerDel, undo, handleUndo };
