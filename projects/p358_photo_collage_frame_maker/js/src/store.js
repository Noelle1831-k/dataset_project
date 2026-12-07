"use strict";

const MAX_IMAGES = 256;
const MAX_FRAMES = 64;
const MAX_PLACEMENTS = 256;
const UNDO_DEPTH = 64;
const MAX_ID = 1000000;

class State {
  constructor() {
    this.canvasW = 0;
    this.canvasH = 0;
    this.images = new Map();
    this.frames = new Map();
    this.places = new Map();
  }

  hasCanvas() {
    return this.canvasW > 0 && this.canvasH > 0;
  }

  area() {
    return this.canvasW * this.canvasH;
  }

  clone() {
    const copy = new State();
    copy.canvasW = this.canvasW;
    copy.canvasH = this.canvasH;
    for (const [key, img] of this.images) {
      copy.images.set(key, { w: img.w, h: img.h });
    }
    for (const [key, frame] of this.frames) {
      copy.frames.set(key, { border: frame.border });
    }
    for (const [key, p] of this.places) {
      copy.places.set(key, {
        pid: p.pid,
        iid: p.iid,
        fid: p.fid,
        x: p.x,
        y: p.y,
        w: p.w,
        h: p.h,
      });
    }
    return copy;
  }

  restore(snapshot) {
    this.canvasW = snapshot.canvasW;
    this.canvasH = snapshot.canvasH;
    this.images = snapshot.images;
    this.frames = snapshot.frames;
    this.places = snapshot.places;
    snapshot.images = new Map();
    snapshot.frames = new Map();
    snapshot.places = new Map();
  }
}

function areaOf(place) {
  return place.w * place.h;
}

function matteOf(place, border) {
  let innerW = place.w - 2 * border;
  let innerH = place.h - 2 * border;
  if (innerW < 0) {
    innerW = 0;
  }
  if (innerH < 0) {
    innerH = 0;
  }
  return place.w * place.h - innerW * innerH;
}

function borderOf(state, fid) {
  const frame = state.frames.get(fid);
  if (frame === undefined) {
    return 0;
  }
  return frame.border;
}

module.exports = {
  State,
  areaOf,
  matteOf,
  borderOf,
  MAX_IMAGES,
  MAX_FRAMES,
  MAX_PLACEMENTS,
  UNDO_DEPTH,
  MAX_ID,
};
