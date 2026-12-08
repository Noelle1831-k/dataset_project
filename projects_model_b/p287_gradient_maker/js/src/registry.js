"use strict";

const { makeGradient, makeStop } = require("./domain");

function compareId(left, right) {
  /** Byte-order string comparison shared by every ordering path. */
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function cloneGradient(source) {
  const stops = source.stops.map((stop) => makeStop(stop.pos, stop.rgb, stop.alpha));
  return makeGradient(source.gid, source.type, source.angle, source.opacity, stops);
}

function createRegistry() {
  /** Closure-backed gradient repository keyed by identifier. */
  const store = new Map();
  return {
    add(gradient) {
      if (store.has(gradient.gid)) {
        return false;
      }
      store.set(gradient.gid, gradient);
      return true;
    },
    get(gid) {
      return store.get(gid) || null;
    },
    remove(gid) {
      if (!store.has(gid)) {
        return false;
      }
      store.delete(gid);
      return true;
    },
    all() {
      const rows = [];
      for (const gradient of store.values()) {
        rows.push(gradient);
      }
      rows.sort((left, right) => compareId(left.gid, right.gid));
      return rows;
    },
    count() {
      return store.size;
    },
    stopTotal() {
      let total = 0;
      for (const gradient of store.values()) {
        total += gradient.stops.length;
      }
      return total;
    },
    clone() {
      return this.all().map((gradient) => cloneGradient(gradient));
    },
    restore(snapshot) {
      store.clear();
      for (const gradient of snapshot) {
        store.set(gradient.gid, cloneGradient(gradient));
      }
    },
  };
}

module.exports = { createRegistry, compareId };
