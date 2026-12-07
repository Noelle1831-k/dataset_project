"use strict";

const { CANVAS_W, CANVAS_H } = require("./domain");

function createRegistry() {
  const items = new Map();

  function add(element) {
    items.set(element.eid, element);
  }

  function get(eid) {
    return items.get(eid);
  }

  function has(eid) {
    return items.has(eid);
  }

  function remove(eid) {
    items.delete(eid);
  }

  function count() {
    return items.size;
  }

  function all() {
    return Array.from(items.keys()).sort().map((key) => items.get(key));
  }

  function state() {
    return new Map(items);
  }

  function restore(snapshot) {
    items.clear();
    for (const [key, value] of snapshot) items.set(key, value);
  }

  function totalArea() {
    let total = 0;
    for (const item of items.values()) total += item.w * item.h;
    return total;
  }

  function bounds() {
    if (items.size === 0) return { x: 0, y: 0, w: 0, h: 0 };
    let minX = CANVAS_W;
    let minY = CANVAS_H;
    let maxX = 0;
    let maxY = 0;
    for (const item of items.values()) {
      minX = Math.min(minX, item.x);
      minY = Math.min(minY, item.y);
      maxX = Math.max(maxX, item.x + item.w);
      maxY = Math.max(maxY, item.y + item.h);
    }
    return { x: minX, y: minY, w: maxX - minX, h: maxY - minY };
  }

  return { add, get, has, remove, count, all, state, restore, totalArea, bounds };
}

module.exports = { createRegistry };
