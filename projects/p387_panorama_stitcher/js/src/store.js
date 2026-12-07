"use strict";

const CAPACITY = 256;

class Frame {
  constructor(fid, x, y, w, h, lum) {
    this.fid = fid;
    this.x = x;
    this.y = y;
    this.w = w;
    this.h = h;
    this.lum = lum;
  }

  area() {
    return this.w * this.h;
  }
}

class Store {
  constructor(capacity = CAPACITY) {
    this.capacity = capacity;
    this.frames = [];
    this.byId = new Map();
  }

  find(fid) {
    return this.byId.get(fid);
  }

  isFull() {
    return this.frames.length >= this.capacity;
  }

  insert(frame) {
    if (this.byId.has(frame.fid)) {
      return false;
    }
    if (this.isFull()) {
      return false;
    }
    this.frames.push(frame);
    this.byId.set(frame.fid, frame);
    return true;
  }

  erase(fid) {
    const frame = this.byId.get(fid);
    if (frame === undefined) {
      return null;
    }
    this.byId.delete(fid);
    let index = 0;
    while (index < this.frames.length) {
      if (this.frames[index] === frame) {
        this.frames.splice(index, 1);
        break;
      }
      index += 1;
    }
    return frame;
  }

  count() {
    return this.frames.length;
  }

  spanWidth() {
    if (this.frames.length === 0) {
      return 0;
    }
    let low = this.frames[0].x;
    let high = this.frames[0].x + this.frames[0].w;
    for (const frame of this.frames) {
      const left = frame.x;
      const right = frame.x + frame.w;
      if (left < low) {
        low = left;
      }
      if (right > high) {
        high = right;
      }
    }
    return high - low;
  }
}

module.exports = { CAPACITY, Frame, Store };
