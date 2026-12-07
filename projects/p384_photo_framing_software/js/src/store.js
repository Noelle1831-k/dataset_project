"use strict";

class Frame {
  constructor(id, style, x, y, w, h, border, effect) {
    this.id = id;
    this.style = style;
    this.x = x;
    this.y = y;
    this.w = w;
    this.h = h;
    this.border = border;
    this.effect = effect;
  }

  area() {
    return this.w * this.h;
  }

  snapshot() {
    return [this.style, this.x, this.y, this.w, this.h, this.border, this.effect];
  }

  restore(state) {
    this.style = state[0];
    this.x = state[1];
    this.y = state[2];
    this.w = state[3];
    this.h = state[4];
    this.border = state[5];
    this.effect = state[6];
  }

  render() {
    return this.id + " " + this.style + " " + this.x + " " + this.y + " " +
      this.w + " " + this.h + " " + this.border + " " + this.effect;
  }
}

class Store {
  constructor() {
    this.resetCanvas(0, 0, "");
  }

  resetCanvas(width, height, bg) {
    this.canvasW = width;
    this.canvasH = height;
    this.bg = bg;
    this.hasCanvas = width > 0 && height > 0;
    this.frames = [];
    this.nextId = 1;
    this.history = [];
  }

  count() {
    return this.frames.length;
  }

  indexOf(fid) {
    for (let i = 0; i < this.frames.length; i += 1) {
      if (this.frames[i].id === fid) {
        return i;
      }
    }
    return -1;
  }

  find(fid) {
    const idx = this.indexOf(fid);
    if (idx < 0) {
      return null;
    }
    return this.frames[idx];
  }

  capacity() {
    return this.canvasW * this.canvasH;
  }

  fits(x, y, w, h) {
    if (x < 0 || y < 0) {
      return false;
    }
    if (x + w > this.canvasW) {
      return false;
    }
    if (y + h > this.canvasH) {
      return false;
    }
    return true;
  }

  insert(style, x, y, w, h, border, effect) {
    const frame = new Frame(this.nextId, style, x, y, w, h, border, effect);
    this.nextId += 1;
    this.frames.push(frame);
    return frame;
  }

  removeAt(idx) {
    const removed = this.frames.splice(idx, 1);
    return removed[0];
  }
}

module.exports = { Frame, Store };
