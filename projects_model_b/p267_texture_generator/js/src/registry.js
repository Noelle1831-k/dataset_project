'use strict';

/** Indexed texture repository with lookup helpers and aggregate counters. */

const { cloneTexture } = require('./domain');

function createRegistry() {
  const items = new Map();
  const order = [];
  const stats = { define: 0, update: 0, remove: 0 };

  function count() {
    return order.length;
  }

  function has(tid) {
    return items.has(tid);
  }

  function get(tid) {
    return items.get(tid);
  }

  function add(tex) {
    items.set(tex.tid, tex);
    order.push(tex.tid);
    return tex;
  }

  function replace(tex) {
    if (!items.has(tex.tid)) {
      return null;
    }
    items.set(tex.tid, tex);
    return tex;
  }

  function remove(tid) {
    if (!items.has(tid)) {
      return null;
    }
    const tex = items.get(tid);
    items.delete(tid);
    const at = order.indexOf(tid);
    if (at >= 0) {
      order.splice(at, 1);
    }
    return tex;
  }

  function ids() {
    return order.slice();
  }

  function values() {
    return order.map((tid) => items.get(tid));
  }

  function bump(name) {
    if (Object.prototype.hasOwnProperty.call(stats, name)) {
      stats[name] += 1;
      return stats[name];
    }
    return 0;
  }

  function counter(name) {
    return stats[name] || 0;
  }

  function totalOf(name) {
    let total = 0;
    for (const tex of values()) {
      total += tex[name];
    }
    return total;
  }

  function snapshot() {
    const clones = new Map();
    for (const entry of items.entries()) {
      clones.set(entry[0], cloneTexture(entry[1]));
    }
    return { clones, order: order.slice() };
  }

  function restore(snap) {
    items.clear();
    for (const entry of snap.clones.entries()) {
      items.set(entry[0], cloneTexture(entry[1]));
    }
    order.length = 0;
    for (const tid of snap.order) {
      order.push(tid);
    }
    return count();
  }

  return { add, bump, count, counter, get, has, ids, remove, replace, restore, snapshot, totalOf, values };
}

module.exports = { createRegistry };
