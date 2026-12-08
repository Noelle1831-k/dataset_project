"use strict";
function createRegistry() {
  let items = [];
  let index = Object.create(null);

  function rebuild() {
    index = Object.create(null);
    items.forEach((item, position) => { index[item.fid] = position; });
  }

  return {
    clear() {
      items = [];
      index = Object.create(null);
    },
    add(facility) {
      items.push(facility);
      index[facility.fid] = items.length - 1;
      return facility;
    },
    get(fid) {
      const position = index[fid];
      return position === undefined ? null : items[position];
    },
    update(fid, appeal, capacity) {
      const facility = this.get(fid);
      if (!facility) return null;
      facility.appeal = appeal;
      facility.capacity = capacity;
      return facility;
    },
    remove(fid) {
      const position = index[fid];
      if (position === undefined) return null;
      const removed = items.splice(position, 1)[0];
      rebuild();
      return removed;
    },
    all() { return items; },
    restore(facilities) {
      items = [];
      index = Object.create(null);
      for (const item of facilities) this.add({ ...item });
    },
    count() { return items.length; },
  };
}

module.exports = { createRegistry };
