"use strict";

/**
 * Indexed segment repository. The canonical scan order is always the sorted
 * identifier order so that every language produces the same rows.
 */
function createRegistry() {
  const items = new Map();
  let rev = 0;

  function get(sid) {
    return items.get(sid);
  }

  function has(sid) {
    return items.has(sid);
  }

  function put(seg) {
    items.set(seg.sid, seg);
  }

  function drop(sid) {
    return items.delete(sid);
  }

  function count() {
    return items.size;
  }

  function ids() {
    return Array.from(items.keys()).sort();
  }

  function ordered() {
    return ids().map((sid) => items.get(sid));
  }

  function bump() {
    rev += 1;
    return rev;
  }

  function snapshot() {
    return { rev, segs: ordered().map((seg) => seg.copy()) };
  }

  function restore(snap) {
    rev = snap.rev;
    items.clear();
    snap.segs.forEach((seg) => items.set(seg.sid, seg.copy()));
  }

  function totalLength() {
    let total = 0;
    items.forEach((seg) => {
      total += seg.length;
    });
    return total;
  }

  return {
    get, has, put, drop, count, ids, ordered, bump, snapshot, restore, totalLength,
    revision: () => rev,
    view: () => items,
  };
}

module.exports = { createRegistry };
