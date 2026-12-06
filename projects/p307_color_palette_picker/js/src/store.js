"use strict";

class Photo {
  constructor(pid, colors) {
    this.pid = pid;
    this.colors = colors.slice();
    this.palette = null;
  }

  colorCount() {
    return this.colors.length;
  }
}

function clonePalette(palette) {
  if (palette === null) {
    return null;
  }
  return palette.map((entry) => [entry[0], entry[1], entry[2], entry[3]]);
}

class Store {
  constructor() {
    this.photos = new Map();
    this.order = [];
  }

  has(pid) {
    return this.photos.has(pid);
  }

  get(pid) {
    const record = this.photos.get(pid);
    return record === undefined ? null : record;
  }

  insert(photo) {
    if (!this.photos.has(photo.pid)) {
      this.order.push(photo.pid);
    }
    this.photos.set(photo.pid, photo);
  }

  remove(pid) {
    if (!this.photos.has(pid)) {
      return false;
    }
    this.photos.delete(pid);
    const index = this.order.indexOf(pid);
    if (index >= 0) {
      this.order.splice(index, 1);
    }
    return true;
  }

  photoCount() {
    return this.photos.size;
  }

  allPhotos() {
    const result = [];
    for (const pid of this.order) {
      const record = this.photos.get(pid);
      if (record !== undefined) {
        result.push(record);
      }
    }
    return result;
  }

  totalColors() {
    let total = 0;
    for (const record of this.allPhotos()) {
      total += record.colorCount();
    }
    return total;
  }

  paletteCount() {
    let done = 0;
    for (const record of this.allPhotos()) {
      if (record.palette !== null) {
        done += 1;
      }
    }
    return done;
  }

  snapshot() {
    const frozen = new Map();
    for (const pid of this.order) {
      const record = this.photos.get(pid);
      frozen.set(pid, [record.colors.slice(), clonePalette(record.palette)]);
    }
    return { frozen, order: this.order.slice() };
  }

  restore(snapshot) {
    this.photos = new Map();
    this.order = snapshot.order.slice();
    for (const pid of this.order) {
      const cell = snapshot.frozen.get(pid);
      const record = new Photo(pid, cell[0]);
      record.palette = clonePalette(cell[1]);
      this.photos.set(pid, record);
    }
  }
}

module.exports = { Photo, Store, clonePalette };
