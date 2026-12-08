"use strict";

function cloneCanvas(canvas) {
  return {
    id: canvas.id,
    width: canvas.width,
    height: canvas.height,
    tone: canvas.tone,
    pattern: canvas.pattern === null ? null : { ...canvas.pattern },
    shapes: canvas.shapes.map((shape) => ({ ...shape })),
  };
}

function createRegistry() {
  let items = new Map();
  let order = [];

  function add(canvas) {
    if (items.has(canvas.id)) {
      return false;
    }
    items.set(canvas.id, canvas);
    order.push(canvas.id);
    return true;
  }

  function get(ident) {
    return items.get(ident);
  }

  function all() {
    return order.map((key) => items.get(key));
  }

  function count() {
    return order.length;
  }

  function patternedCount() {
    let total = 0;
    for (const canvas of all()) {
      if (canvas.pattern !== null) {
        total += 1;
      }
    }
    return total;
  }

  function snapshot() {
    const copy = new Map();
    for (const [key, canvas] of items.entries()) {
      copy.set(key, cloneCanvas(canvas));
    }
    return { order: order.slice(), items: copy };
  }

  function restore(snap) {
    order = snap.order.slice();
    items = new Map();
    for (const [key, canvas] of snap.items.entries()) {
      items.set(key, cloneCanvas(canvas));
    }
  }

  return { add, get, all, count, patternedCount, snapshot, restore };
}

module.exports = { createRegistry };
