"use strict";

const { createChord, cloneChord } = require("./domain");

function createRegistry() {
  const items = Object.create(null);
  const order = [];

  function count() {
    return order.length;
  }

  function has(cid) {
    return Object.prototype.hasOwnProperty.call(items, cid);
  }

  function get(cid) {
    return has(cid) ? items[cid] : undefined;
  }

  function previousRoot(cid) {
    const position = order.indexOf(cid);
    return position <= 0 ? null : items[order[position - 1]].root;
  }

  function add(cid, root, quality, beats) {
    const chord = createChord(cid, root, quality, beats, order.length);
    items[cid] = chord;
    order.push(cid);
    return chord;
  }

  function update(cid, field, value) {
    const old = items[cid];
    const root = field === "root" ? value : old.root;
    const quality = field === "quality" ? value : old.quality;
    const beats = field === "beats" ? value : old.beats;
    const chord = createChord(cid, root, quality, beats, old.seq);
    items[cid] = chord;
    return chord;
  }

  function reindex() {
    for (let position = 0; position < order.length; position += 1) {
      items[order[position]].seq = position;
    }
  }

  function remove(cid) {
    delete items[cid];
    const position = order.indexOf(cid);
    order.splice(position, 1);
    reindex();
  }

  function snapshot() {
    return order.map((cid) => cloneChord(items[cid]));
  }

  function restore(state) {
    for (const cid of order) {
      delete items[cid];
    }
    order.length = 0;
    for (const saved of state) {
      const chord = cloneChord(saved);
      items[chord.cid] = chord;
      order.push(chord.cid);
    }
  }

  return { items, order, count, has, get, previousRoot, add, update, remove, snapshot, restore };
}

module.exports = { createRegistry };
